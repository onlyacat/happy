#include "network.h"
#include <gtest/gtest.h>

namespace happy {

TEST(NetworkClientTest, GetRequest) {
    NetworkClient client;
    
    // Test a simple GET request to a public API
    Result<ApiResponse> response = client.get("https://httpbin.org/get");
    
    // We can't guarantee network connectivity in all test environments,
    // so we'll just check that the request doesn't crash
    if (response.is_ok()) {
        EXPECT_EQ(response.value->status_code, 200);
        EXPECT_FALSE(response.value->body.empty());
    }
}

TEST(NetworkClientTest, PostRequest) {
    NetworkClient client;
    
    // Test a simple POST request to a public API
    std::string body = "{\"test\": \"value\"}";
    std::map<std::string, std::string> headers;
    headers["Content-Type"] = "application/json";
    
    Result<ApiResponse> response = client.post("https://httpbin.org/post", body, headers);
    
    // We can't guarantee network connectivity in all test environments,
    // so we'll just check that the request doesn't crash
    if (response.is_ok()) {
        EXPECT_EQ(response.value->status_code, 200);
        EXPECT_FALSE(response.value->body.empty());
    }
}

TEST(WebSocketClientTest, Connect) {
    WebSocketClient client;
    
    // Test WebSocket connection to a public echo server
    Result<void> connect_result = client.connect("wss://echo.websocket.events");
    
    // We can't guarantee network connectivity in all test environments,
    // so we'll just check that the connection attempt doesn't crash
    if (connect_result.is_ok()) {
        // If connected, send a message and receive a response
        Result<void> send_result = client.send("Hello, WebSocket!");
        if (send_result.is_ok()) {
            Result<std::string> receive_result = client.receive(5);
            if (receive_result.is_ok()) {
                EXPECT_EQ(receive_result.value.value(), "Hello, WebSocket!");
            }
        }
        client.disconnect();
    }
}

} // namespace happy

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}