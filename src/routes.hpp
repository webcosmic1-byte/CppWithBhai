#pragma once
#include "crow.h"
#include <string>

inline crow::response htmlResp(const std::string& body, const std::string& mime) {
    crow::response r(200, body);
    r.set_header("Content-Type", mime);
    return r;
}

std::string readFile(const std::string& path);

void addStaticRoutes(crow::SimpleApp& app);
void addChatRoutes(crow::SimpleApp& app, const std::string& apiKey, const std::string& model);
void addFileRoutes(crow::SimpleApp& app);
