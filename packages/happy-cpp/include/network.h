#ifndef HAPPY_NETWORK_H
#define HAPPY_NETWORK_H

#include "types.h"
#include <string>
#include <map>
#include <vector>

namespace happy {

class NetworkClient {
public:
    NetworkClient();
    ~NetworkClient();
    
    /**
     * Send HTTP GET request
     * @param url URL to send request to
     * @param headers HTTP headers
     * @return Result with ApiResponse or error
     */
    Result<ApiResponse> get(const std::string& url, const std::map<std::string, std::string>& headers = {});
    
    /**
     * Send HTTP POST request
     * @param url URL to send request to
     * @param body Request body
     * @param headers HTTP headers
     * @return Result with ApiResponse or error
     */
    Result<ApiResponse> post(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers = {});
    
    /**
     * Send HTTP PUT request
     * @param url URL to send request to
     * @param body Request body
     * @param headers HTTP headers
     * @return Result with ApiResponse or error
     */
    Result<ApiResponse> put(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers = {});
    
    /**
     * Send HTTP DELETE request
     * @param url URL to send request to
     * @param headers HTTP headers
     * @return Result with ApiResponse or error
     */
    Result<ApiResponse> del(const std::string& url, const std::map<std::string, std::string>& headers = {});
    
    /**
     * Set timeout for requests
     * @param timeout Timeout in seconds
     */
    void set_timeout(int timeout);
    
private:
    struct Impl; // Pimpl idiom
    Impl* impl;
};

class WebSocketClient {
public:
    WebSocketClient();
    ~WebSocketClient();
    
    /**
     * Connect to WebSocket server
     * @param url WebSocket server URL
     * @param headers HTTP headers
     * @return Result with success or error
     */
    Result<void> connect(const std::string& url, const std::map<std::string, std::string>& headers = {});
    
    /**
     * Send message over WebSocket
     * @param message Message to send
     * @return Result with success or error
     */
    Result<void> send(const std::string& message);
    
    /**
     * Receive message from WebSocket
     * @param timeout Timeout in seconds
     * @return Result with received message or error
     */
    Result<std::string> receive(int timeout = 30);
    
    /**
     * Disconnect from WebSocket server
     */
    void disconnect();
    
    /**
     * Check if connected
     * @return True if connected, false otherwise
     */
    bool is_connected() const;
    
private:
    struct Impl; // Pimpl idiom
    Impl* impl;
};

} // namespace happy

#endif // HAPPY_NETWORK_H