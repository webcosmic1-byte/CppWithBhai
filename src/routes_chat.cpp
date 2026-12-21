#include "routes.hpp"
#include "groq.hpp"
#include "store.hpp"
#include "upload.hpp"
#include <nlohmann/json.hpp>
#include <vector>
using json = nlohmann::json;

static const char* SYSTEM_PROMPT =
    "You are a helpful assistant on a website. Reply in the same language the user writes in. "
    "Use plain text with simple markdown. If the user asks for an image, return a valid inline "
    "<svg width=... height=...>...</svg> block, because you are a text model. "
    "Never claim you can control a device or run shell commands.";

void addChatRoutes(crow::SimpleApp& app, const std::string& apiKey, const std::string& model) {
    CROW_ROUTE(app, "/api/chat").methods("POST"_method)([apiKey, model](const crow::request& req) {
        json in = json::parse(req.body, nullptr, false);
        if (in.is_discarded() || !in.contains("messages"))
            return crow::response(400, "{\"ok\":false,\"error\":\"bad json\"}");

        std::vector<ChatMsg> msgs;
        ChatMsg sys;
        sys.role = "system";
        sys.content = SYSTEM_PROMPT;
        msgs.push_back(sys);

        for (size_t i = 0; i < in["messages"].size(); ++i) {
            const json& m = in["messages"][i];
            ChatMsg cm;
            cm.role = m.value("role", "user");
            cm.content = m.value("content", "");
            msgs.push_back(cm);
        }

        if (in.contains("files") && in["files"].is_array() && !msgs.empty()) {
            std::string manifest, texts;
            for (size_t i = 0; i < in["files"].size(); ++i) {
                Blob b;
                if (!storeGet(in["files"][i].get<std::string>(), b)) continue;
                std::string t = textPreview(b.data, b.mime, b.name);
                if (t.empty() && kindOf(b.mime, b.name) == "pdf") t = pdfText(b.data);
                manifest += "- " + b.name + " (" + b.mime + ", " +
                            std::to_string((long)b.data.size()) + " bytes)";
                if (t.empty()) {
                    manifest += " [text nahi padha ja saka]\n";
                } else {
                    manifest += "\n";
                    texts += joinFileText("", b.name, t);
                }
            }
            if (!manifest.empty())
                msgs.back().content += "\n\nAttached files:\n" + manifest + texts;
        }

        GroqReply gr = groqChat(msgs, apiKey, model);
        json out;
        if (!gr.ok) {
            out["ok"] = false;
            out["error"] = gr.error;
            return htmlResp(out.dump(), "application/json");
        }
        out["ok"] = true;
        out["id"] = storePut("reply", "text/plain", gr.text);
        out["reply"] = gr.text;
        out["tokens"] = gr.tokens;
        return htmlResp(out.dump(), "application/json");
    });
}
