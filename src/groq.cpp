#include "groq.hpp"
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static size_t writeCb(void* p, size_t s, size_t n, void* u) {
    ((std::string*)u)->append((char*)p, s * n);
    return s * n;
}

GroqReply groqChat(const std::vector<ChatMsg>& msgs,
                   const std::string& apiKey,
                   const std::string& model) {
    GroqReply r;
    if (apiKey.empty()) { r.error = "GROQ_API_KEY set nahi hai"; return r; }

    json body;
    body["model"] = model;
    body["max_tokens"] = 2048;
    body["messages"] = json::array();
    for (size_t i = 0; i < msgs.size(); ++i) {
        json m;
        m["role"] = msgs[i].role;
        m["content"] = msgs[i].content;
        body["messages"].push_back(m);
    }
    std::string payload = body.dump();

    CURL* c = curl_easy_init();
    if (!c) { r.error = "curl_easy_init fail"; return r; }

    std::string resp;
    struct curl_slist* h = nullptr;
    h = curl_slist_append(h, "Content-Type: application/json");
    h = curl_slist_append(h, ("Authorization: Bearer " + apiKey).c_str());

    curl_easy_setopt(c, CURLOPT_URL, "https://api.groq.com/openai/v1/chat/completions");
    curl_easy_setopt(c, CURLOPT_HTTPHEADER, h);
    curl_easy_setopt(c, CURLOPT_POSTFIELDS, payload.c_str());
    curl_easy_setopt(c, CURLOPT_POSTFIELDSIZE, (long)payload.size());
    curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, writeCb);
    curl_easy_setopt(c, CURLOPT_WRITEDATA, &resp);
    curl_easy_setopt(c, CURLOPT_CONNECTTIMEOUT, 20L);
    curl_easy_setopt(c, CURLOPT_TIMEOUT, 120L);
    curl_easy_setopt(c, CURLOPT_USERAGENT, "groqchat-web/1.0");

    CURLcode rc = curl_easy_perform(c);
    long code = 0;
    curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, &code);
    curl_slist_free_all(h);
    curl_easy_cleanup(c);

    if (rc != CURLE_OK) { r.error = curl_easy_strerror(rc); return r; }

    json j = json::parse(resp, nullptr, false);
    if (j.is_discarded()) { r.error = "bad JSON: " + resp.substr(0, 200); return r; }

    if (code != 200) {
        if (j.contains("error") && j["error"].is_object() && j["error"].contains("message"))
            r.error = j["error"]["message"].get<std::string>();
        else
            r.error = "HTTP " + std::to_string(code);
        return r;
    }
    if (!j.contains("choices") || !j["choices"].is_array() || j["choices"].empty()) {
        r.error = "choices nahi mila";
        return r;
    }
    const json& first = j["choices"][0];
    if (!first.contains("message") || !first["message"].contains("content") ||
        !first["message"]["content"].is_string()) {
        r.error = "content nahi mila";
        return r;
    }
    r.text = first["message"]["content"].get<std::string>();
    if (j.contains("usage") && j["usage"].contains("total_tokens"))
        r.tokens = (long)j["usage"]["total_tokens"].get<double>();
    r.ok = true;
    return r;
}
