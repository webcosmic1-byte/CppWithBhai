#include "crow.h"
#include "routes.hpp"
#include <cstdlib>

int main() {
    const char* k = std::getenv("GROQ_API_KEY");
    std::string apiKey = k ? k : "";
    const char* m = std::getenv("GROQ_MODEL");
    std::string model = m ? m : "openai/gpt-oss-120b";
    int port = 8080;
    if (const char* p = std::getenv("PORT")) port = atoi(p);

    crow::SimpleApp app;
    addStaticRoutes(app);
    addChatRoutes(app, apiKey, model);
    addFileRoutes(app);

    app.port(port).multithreaded().run();
    return 0;
}
