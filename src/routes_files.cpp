#include "routes.hpp"
#include "store.hpp"
#include "upload.hpp"
#include "export.hpp"
#include <nlohmann/json.hpp>
using json = nlohmann::json;

void addFileRoutes(crow::SimpleApp& app) {
    // embed / download uploaded file
    CROW_ROUTE(app, "/file/<string>")([](std::string id) {
        Blob b;
        if (!storeGet(id, b)) return crow::response(404, "not found");
        crow::response r(200, b.data);
        r.set_header("Content-Type", b.mime);
        r.set_header("Content-Disposition", "inline; filename=\"" + b.name + "\"");
        return r;
    });

    // generated download: /export/<id>?fmt=pdf|txt|md|html|svg
    CROW_ROUTE(app, "/export/<string>")([](const crow::request& req, std::string id) {
        Blob b;
        if (!storeGet(id, b)) return crow::response(404, "not found");
        const char* f = req.url_params.get("fmt");
        std::string fmt = f ? f : "txt";
        Export e = exportAs(fmt, "Groq Chat", b.data);
        crow::response r(200, e.body);
        r.set_header("Content-Type", e.mime);
        r.set_header("Content-Disposition", "attachment; filename=\"" + e.filename + "\"");
        return r;
    });

    // same export, but JSON + base64 (browser download ke liye)
    CROW_ROUTE(app, "/api/export/<string>").methods("POST"_method)
    ([](const crow::request& req, std::string id) {
        json in = json::parse(req.body, nullptr, false);
        std::string fmt = in.is_discarded() ? "txt" : in.value("fmt", "txt");
        std::string text = in.is_discarded() ? "" : in.value("text", "");
        Blob b;
        if (text.empty() && !storeGet(id, b)) return crow::response(404, "not found");
        Export e = exportAs(fmt, "Groq Chat", text.empty() ? b.data : text);
        json out;
        out["ok"] = true;
        out["mime"] = e.mime;
        out["filename"] = e.filename;
        out["data"] = b64encode(e.body);
        return htmlResp(out.dump(), "application/json");
    });
}
