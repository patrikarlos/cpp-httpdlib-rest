#include <iostream>
#include <random>
#include <string>
#include "httplib.h"

// Printable ASCII characters: digits, letters, basic symbols
static const std::string CHARSET =
    "abcdefghijklmnopqrstuvwxyz"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "0123456789"
    "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~ ";

// Generate a random string of length 'len' using printable characters.
std::string random_data(size_t len) {
    static thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, CHARSET.size() - 1);

    std::string out;
    out.reserve(len+1);

    for (size_t i = 0; i < len; i++) {
        out.push_back(CHARSET[dist(rng)]);
    }
    out.push_back('\n');
    return out;
}


int main() {
    httplib::Server server;
    server.set_payload_max_length(100 * 1024 * 1024); // 100 MB

    // Simple test endpoint
    server.Get("/test", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("OK\n", "text/plain");
    });

    // Optional: health/liveness endpoint
    server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("healthy\n", "text/plain");
    });
    
    // ------------------------------------------------------------
    // /data  (random size 128 bytes - 1 MiB)
    // ------------------------------------------------------------
    server.Get("/data", [](const httplib::Request&, httplib::Response& res) {
      static thread_local std::mt19937 rng(std::random_device{}());
      std::uniform_int_distribution<size_t> size_dist(128, 1024 * 1024);
      
      size_t size = size_dist(rng);
      std::string payload = random_data(size);
      
      res.set_content(payload, "text/plain");
    });
    
    // ------------------------------------------------------------
    // /data/<size>
    // Example: /data/5000  → returns 5000 bytes of random data
    //
    // Limit: max 1 MiB to prevent insane allocation.
    // ------------------------------------------------------------
    server.Get(R"(/data/(\d+))", [](const httplib::Request& req, httplib::Response& res) {
      size_t requested = std::stoull(req.matches[1]);
      const size_t MAX_SIZE = 1024 * 1024; // 1 MiB
      
      if (requested > MAX_SIZE) {
	res.status = 400;
	res.set_content("Requested size exceeds max allowed 1 MiB.\n", "text/plain");
	return;
      }
      
      std::string payload = random_data(requested);
      res.set_content(payload, "text/plain");
    });


    // ------------------------------------------------------------
    // POST /upload
    // Reads data from the client, discards it, and returns byte count
    // ------------------------------------------------------------
    server.Post("/upload", [](const httplib::Request& req, httplib::Response& res) {
      size_t bytes = req.body.size();
      
      // Return plain text; could also return JSON
      res.set_content("Received bytes: " + std::to_string(bytes) + "\n", "text/plain");
    });
    
    // ------------------------------------------------------------
    // PUT /upload
    // Same behavior as POST
    // ------------------------------------------------------------
    server.Put("/upload", [](const httplib::Request& req, httplib::Response& res) {
      size_t bytes = req.body.size();
      res.set_content("Received bytes: " + std::to_string(bytes) + "\n", "text/plain");
    });
    
    
    std::cout << "Starting server on http://127.0.0.1:8080\n";
    server.listen("127.0.0.1", 8080);
}
