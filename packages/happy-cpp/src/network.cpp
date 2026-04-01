#include "network.h"
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast.hpp>
#include <iostream>

namespace happy {

namespace asio = boost::asio;
namespace ssl = asio::ssl;
namespace beast = boost::beast;
namespace http = beast::http;
using tcp = asio::ip::tcp;

// NetworkClient implementation

struct NetworkClient::Impl {
    asio::io_context io_context;
    ssl::context ssl_context{ssl::context::tls_client};
    int timeout = 30; // Default timeout in seconds
    
    Impl() {
        // Set up SSL context
        ssl_context.set_default_verify_paths();
        ssl_context.set_verify_mode(ssl::verify_peer);
    }
    
    Result<ApiResponse> request(const std::string& method, const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers) {
        try {
            // Parse URL
            std::string protocol, host, path;
            int port;
            parse_url(url, protocol, host, port, path);
            
            // Create socket
            tcp::resolver resolver(io_context);
            
            ApiResponse response;
            
            if (protocol == "https") {
                // HTTPS connection
                ssl::stream<tcp::socket> socket(io_context, ssl_context);
                
                // Set SNI host name
                if (!SSL_set_tlsext_host_name(socket.native_handle(), host.c_str())) {
                    throw beast::system_error(
                        beast::error_code(static_cast<int>(::ERR_get_error()), asio::error::get_ssl_category()),
                        "Failed to set SNI host name"
                    );
                }
                
                // Resolve host
                auto endpoints = resolver.resolve(host, std::to_string(port));
                
                // Connect
                asio::connect(socket.next_layer(), endpoints);
                
                // Handshake
                socket.handshake(ssl::stream_base::client);
                
                // Send request
                send_http_request(socket, method, host, path, body, headers, response);
                
            } else {
                // HTTP connection
                tcp::socket socket(io_context);
                
                // Resolve host
                auto endpoints = resolver.resolve(host, std::to_string(port));
                
                // Connect
                asio::connect(socket, endpoints);
                
                // Send request
                send_http_request(socket, method, host, path, body, headers, response);
            }
            
            return Result<ApiResponse>{response, std::nullopt};
            
        } catch (const std::exception& e) {
            return Result<ApiResponse>{std::nullopt, Error{std::string("Network error: ") + e.what()}};
        }
    }
    
    template <typename Stream>
    void send_http_request(Stream& stream, const std::string& method, const std::string& host, const std::string& path, const std::string& body, const std::map<std::string, std::string>& headers, ApiResponse& response) {
        // Create request
        http::request<http::string_body> req(http::string_to_verb(method), path, 11);
        req.set(http::field::host, host);
        req.set(http::field::user_agent, "Happy Coder C++");
        
        // Add custom headers
        for (const auto& [key, value] : headers) {
            req.set(key, value);
        }
        
        // Set body if provided
        if (!body.empty()) {
            req.set(http::field::content_length, std::to_string(body.size()));
            req.body() = body;
        }
        
        // Send request
        http::write(stream, req);
        
        // Receive response
        beast::flat_buffer buffer;
        http::response<http::dynamic_body> res;
        http::read(stream, buffer, res);
        
        // Fill response structure
        response.status_code = res.result_int();
        response.body = beast::buffers_to_string(res.body().data());
        
        // Copy headers
        for (const auto& field : res) {
            response.headers[std::string(field.name_string())] = std::string(field.value());
        }
    }
    
    void parse_url(const std::string& url, std::string& protocol, std::string& host, int& port, std::string& path) {
        // Parse protocol
        size_t proto_end = url.find("://");
        if (proto_end == std::string::npos) {
            throw std::runtime_error("Invalid URL: missing protocol");
        }
        
        protocol = url.substr(0, proto_end);
        std::string rest = url.substr(proto_end + 3);
        
        // Parse host and port
        size_t path_start = rest.find("/");
        std::string host_port = rest;
        if (path_start != std::string::npos) {
            host_port = rest.substr(0, path_start);
            path = rest.substr(path_start);
        } else {
            path = "/";
        }
        
        // Parse port
        size_t port_start = host_port.find(":");
        if (port_start != std::string::npos) {
            host = host_port.substr(0, port_start);
            port = std::stoi(host_port.substr(port_start + 1));
        } else {
            host = host_port;
            port = (protocol == "https") ? 443 : 80;
        }
    }
};

NetworkClient::NetworkClient() : impl(new Impl()) {}

NetworkClient::~NetworkClient() {
    delete impl;
}

Result<ApiResponse> NetworkClient::get(const std::string& url, const std::map<std::string, std::string>& headers) {
    return impl->request("GET", url, "", headers);
}

Result<ApiResponse> NetworkClient::post(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers) {
    return impl->request("POST", url, body, headers);
}

Result<ApiResponse> NetworkClient::put(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers) {
    return impl->request("PUT", url, body, headers);
}

Result<ApiResponse> NetworkClient::del(const std::string& url, const std::map<std::string, std::string>& headers) {
    return impl->request("DELETE", url, "", headers);
}

void NetworkClient::set_timeout(int timeout) {
    impl->timeout = timeout;
}

// WebSocketClient implementation

struct WebSocketClient::Impl {
    asio::io_context io_context;
    ssl::context ssl_context{ssl::context::tls_client};
    std::unique_ptr<beast::websocket::stream<ssl::stream<tcp::socket>>> ws_ssl;
    std::unique_ptr<beast::websocket::stream<tcp::socket>> ws;
    bool connected = false;
    
    Impl() {
        // Set up SSL context
        ssl_context.set_default_verify_paths();
        ssl_context.set_verify_mode(ssl::verify_peer);
    }
    
    Result<void> connect(const std::string& url, const std::map<std::string, std::string>& headers) {
        try {
            // Parse URL
            std::string protocol, host, path;
            int port;
            parse_url(url, protocol, host, port, path);
            
            if (protocol == "wss") {
                // WSS connection
                ws_ssl = std::make_unique<beast::websocket::stream<ssl::stream<tcp::socket>>>(io_context, ssl_context);
                
                // Set SNI host name
                if (!SSL_set_tlsext_host_name(ws_ssl->next_layer().native_handle(), host.c_str())) {
                    throw beast::system_error(
                        beast::error_code(static_cast<int>(::ERR_get_error()), asio::error::get_ssl_category()),
                        "Failed to set SNI host name"
                    );
                }
                
                // Resolve host
                tcp::resolver resolver(io_context);
                auto endpoints = resolver.resolve(host, std::to_string(port));
                
                // Connect
                asio::connect(ws_ssl->next_layer().next_layer(), endpoints);
                
                // SSL handshake
                ws_ssl->next_layer().handshake(ssl::stream_base::client);
                
                // WebSocket handshake
                ws_ssl->set_option(beast::websocket::stream_base::decorator(
                    [&headers](beast::websocket::request_type& req) {
                        for (const auto& [key, value] : headers) {
                            req.set(key, value);
                        }
                    }
                ));
                ws_ssl->handshake(host, path);
                
            } else {
                // WS connection
                ws = std::make_unique<beast::websocket::stream<tcp::socket>>(io_context);
                
                // Resolve host
                tcp::resolver resolver(io_context);
                auto endpoints = resolver.resolve(host, std::to_string(port));
                
                // Connect
                asio::connect(ws->next_layer(), endpoints);
                
                // WebSocket handshake
                ws->set_option(beast::websocket::stream_base::decorator(
                    [&headers](beast::websocket::request_type& req) {
                        for (const auto& [key, value] : headers) {
                            req.set(key, value);
                        }
                    }
                ));
                ws->handshake(host, path);
            }
            
            connected = true;
            return Result<void>{std::nullopt, std::nullopt};
            
        } catch (const std::exception& e) {
            connected = false;
            return Result<void>{std::nullopt, Error{std::string("WebSocket connection error: ") + e.what()}};
        }
    }
    
    Result<void> send(const std::string& message) {
        try {
            if (!connected) {
                return Result<void>{std::nullopt, Error{"Not connected"}};
            }
            
            if (ws_ssl) {
                ws_ssl->write(asio::buffer(message));
            } else if (ws) {
                ws->write(asio::buffer(message));
            } else {
                return Result<void>{std::nullopt, Error{"Not connected"}};
            }
            
            return Result<void>{std::nullopt, std::nullopt};
            
        } catch (const std::exception& e) {
            connected = false;
            return Result<void>{std::nullopt, Error{std::string("WebSocket send error: ") + e.what()}};
        }
    }
    
    Result<std::string> receive(int timeout) {
        try {
            if (!connected) {
                return Result<std::string>{std::nullopt, Error{"Not connected"}};
            }
            
            beast::flat_buffer buffer;
            
            if (ws_ssl) {
                ws_ssl->read(buffer);
            } else if (ws) {
                ws->read(buffer);
            } else {
                return Result<std::string>{std::nullopt, Error{"Not connected"}};
            }
            
            return Result<std::string>{beast::buffers_to_string(buffer.data()), std::nullopt};
            
        } catch (const std::exception& e) {
            connected = false;
            return Result<std::string>{std::nullopt, Error{std::string("WebSocket receive error: ") + e.what()}};
        }
    }
    
    void disconnect() {
        try {
            if (ws_ssl) {
                ws_ssl->close(beast::websocket::close_code::normal);
            } else if (ws) {
                ws->close(beast::websocket::close_code::normal);
            }
        } catch (...) {
            // Ignore errors when closing
        }
        connected = false;
    }
    
    bool is_connected() const {
        return connected;
    }
    
    void parse_url(const std::string& url, std::string& protocol, std::string& host, int& port, std::string& path) {
        // Parse protocol
        size_t proto_end = url.find("://");
        if (proto_end == std::string::npos) {
            throw std::runtime_error("Invalid URL: missing protocol");
        }
        
        protocol = url.substr(0, proto_end);
        std::string rest = url.substr(proto_end + 3);
        
        // Parse host and port
        size_t path_start = rest.find("/");
        std::string host_port = rest;
        if (path_start != std::string::npos) {
            host_port = rest.substr(0, path_start);
            path = rest.substr(path_start);
        } else {
            path = "/";
        }
        
        // Parse port
        size_t port_start = host_port.find(":");
        if (port_start != std::string::npos) {
            host = host_port.substr(0, port_start);
            port = std::stoi(host_port.substr(port_start + 1));
        } else {
            host = host_port;
            port = (protocol == "wss") ? 443 : 80;
        }
    }
};

WebSocketClient::WebSocketClient() : impl(new Impl()) {}

WebSocketClient::~WebSocketClient() {
    delete impl;
}

Result<void> WebSocketClient::connect(const std::string& url, const std::map<std::string, std::string>& headers) {
    return impl->connect(url, headers);
}

Result<void> WebSocketClient::send(const std::string& message) {
    return impl->send(message);
}

Result<std::string> WebSocketClient::receive(int timeout) {
    return impl->receive(timeout);
}

void WebSocketClient::disconnect() {
    impl->disconnect();
}

bool WebSocketClient::is_connected() const {
    return impl->is_connected();
}

} // namespace happy