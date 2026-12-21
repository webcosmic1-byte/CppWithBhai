#pragma once
#include <string>
#include <vector>

struct ChatMsg {
    std::string role;     // "system" | "user" | "assistant"
    std::string content;
};

struct GroqReply {
    bool ok = false;
    std::string text;
    std::string error;
    long tokens = 0;
};

// Groq ke OpenAI-compatible endpoint ko call karta hai.
GroqReply groqChat(const std::vector<ChatMsg>& msgs,
                   const std::string& apiKey,
                   const std::string& model);
                   
