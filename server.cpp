#include <boost/asio.hpp>
#include <iostream>
#include <string>
#include <memory>

using boost::asio::ip::tcp;

class HttpServer {
private:
    boost::asio::io_context& io_context_;
    tcp::acceptor acceptor_;

public:
    HttpServer(boost::asio::io_context& io_context, short port)
        : io_context_(io_context),
        acceptor_(io_context, tcp::endpoint(tcp::v4(), port)) {

        std::cout << "HTTP Server starting on port " << port << std::endl;
        std::cout << "Visit: http://localhost:" << port << std::endl;
        start_accept();
    }

private:
    void start_accept() {
        auto new_socket = std::make_shared<tcp::socket>(io_context_);

        acceptor_.async_accept(*new_socket,
            [this, new_socket](const boost::system::error_code& error) {
                handle_accept(new_socket, error);
            });
    }

    void handle_accept(std::shared_ptr<tcp::socket> socket,
        const boost::system::error_code& error) {

        if (!error) {
            std::cout << "Connection from: "
                << socket->remote_endpoint().address().to_string()
                << ":" << socket->remote_endpoint().port() << std::endl;

            // Создаем HTTP ответ
            std::string html_content =
                "<!DOCTYPE html>"
                "<html>"
                "<head><title>Boost.Asio HTTP Server</title>"
                "<meta charset='utf-8'>"
                "</head>"
                "<body style='font-family: Arial, sans-serif; margin: 40px; background-color: #f5f5f5;'>"
                "<div style='background-color: white; padding: 30px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1);'>"
                "<h1 style='color: #2c5aa0;'> Boost.Asio HTTP Server</h1>"
                "<p><strong>Status:</strong> <span style='color: green;'>Running</span></p>"
                "<p><strong>Remote Address:</strong> " + socket->remote_endpoint().address().to_string() + "</p>"
                "<p><strong>Local Time:</strong> " + std::to_string(std::time(nullptr)) + "</p>"
                "<hr>"
                "<h2>About This Server</h2>"
                "<p>This is a simple HTTP server built with <strong>Boost.Asio</strong>.</p>"
                "<ul>"
                "<li>Handles HTTP requests asynchronously</li>"
                "<li>Provides HTML response in browser</li>"
                "<li>Shows connection details</li>"
                "</ul>"
                "<footer style='margin-top: 40px; color: #666;'>"
                "Boost.Asio Network Server &copy; " + std::to_string(std::time(nullptr)) + ""
                "</footer>"
                "</div>"
                "</body>"
                "</html>";

            // HTTP ответ с Content-Length
            std::string response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html; charset=UTF-8\r\n"
                "Content-Length: " + std::to_string(html_content.length()) + "\r\n"
                "Connection: close\r\n"
                "\r\n"
                + html_content;

            try {
                // Отправляем HTTP ответ
                boost::asio::write(*socket, boost::asio::buffer(response));
            }
            catch (const std::exception& e) {
                std::cerr << "Error sending response: " << e.what() << std::endl;
            }
        }
        else {
            std::cerr << "Accept error: " << error.message() << std::endl;
        }

        // Продолжаем принимать новые соединения
        start_accept();
    }
};

int main() {
    try {
        boost::asio::io_context io_context;

        HttpServer server(io_context, 12345);

        std::cout << "Server running. Press Ctrl+C to stop." << std::endl;
        io_context.run();

    }
    catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "Code izmenen 2";

    return 0;
}