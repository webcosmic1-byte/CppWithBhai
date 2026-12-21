#include "routes.hpp"
#include "store.hpp"
#include "upload.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sstream>
using json = nlohmann::json;

std::string readFile(const std::string& path) {
    std::ifstream f(path.c_str(), std::ios::binary);
    if (!f) return "";
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void addStaticRoutes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/")([]() {
        return htmlResp(readFile("public/index.html"), "text/html; charset=utf-8");
    });
    CROW_ROUTE(app, "/app.js")([]() {
        return htmlResp(readFile("public/app.js"), "text/javascript; charset=utf-8");
    });
    CROW_ROUTE(app, "/ui.js")([]() {
        return htmlResp(readFile("public/ui.js"), "text/javascript; charset=utf-8");
    });
    CROW_ROUTE(app, "/md.js")([]() {
        return htmlResp(readFile("public/md.js"), "text/javascript; charset=utf-8");
    });
    CROW_ROUTE(app, "/style.css")([]() {
        return htmlResp(readFile("public/style.css"), "text/css; charset=utf-8");
    });
    CROW_ROUTE(app, "/health")([]() {
        json j;
        j["ok"] = true;
        j["files"] = (long)storeCount();
        return htmlResp(j.dump(), "application/json");
    });

    // {name, mime, data(base64)} -> {ok, id, name, mime, size, kind}
    CROW_ROUTE(app, "/api/upload").methods("POST"_method)([](const crow::request& req) {
        json in = json::parse(req.body, nullptr, false);
        if (in.is_discarded() || !in.contains("data"))
            return crow::response(400, "{\"ok\":false,\"error\":\"bad json\"}");
        std::string name = in.value("name", "file.txt");
        std::string mime = in.value("mime", guessMime(name));
        std::string raw = b64decode(in["data"].get<std::string>());
        if (raw.size() > 5 * 1024 * 1024)
            return crow::response(413, "{\"ok\":false,\"error\":\"file 5MB se bada hai\"}");
        std::string id = storePut(name, mime, raw);
        json out;
        out["ok"] = true;
        out["id"] = id;
        out["name"] = name;
        out["mime"] = mime;
        out["size"] = (long)raw.size();
        out["kind"] = kindOf(mime, name);
        return htmlResp(out.dump(), "application/json");
    });
}
