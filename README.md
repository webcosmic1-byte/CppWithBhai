# Groq Chat — Crow web app

Ek chhota chat website: Crow (C++) backend + Groq API + plain HTML/JS frontend.
Koi device command nahi, koi Automate nahi — sirf chatbot.

## Features
- Chat with Groq (default model `openai/gpt-oss-120b`)
- File upload (max 5MB): image/pdf/text ke liye page me **preview card** + download link
- Text files ka content bot ko bheja jaata hai (6000 chars tak)
- Har bot reply pe download buttons: **TXT / MD / PDF / HTML / SVG**
- Bot `<svg>` bheje to wahi SVG image download hoti hai; warna reply ka SVG card banti hai

## Files (har file 100 line se kam)
```
CMakeLists.txt          build
Dockerfile              Render deploy
src/main.cpp            env + app start
src/routes.hpp          shared helper
src/routes_static.cpp   /, /app.js, /ui.js, /style.css, /health, /api/upload
src/routes_chat.cpp     /api/chat  (Groq call)
src/routes_files.cpp    /file/<id>, /export/<id>
src/groq.cpp            libcurl + nlohmann
src/store.cpp           in-memory files (id -> blob)
src/upload.cpp          base64, mime guess, text preview
src/export_text.cpp     txt / md / html / svg
src/export_pdf.cpp      haath se likha PDF writer
public/index.html       page
public/style.css        style
public/ui.js            render + file card
public/app.js           send + upload
```

## Env vars (Render me daalo)
| Name | Value |
|---|---|
| `GROQ_API_KEY` | tumhari `gsk_...` key (secret) |
| `GROQ_MODEL` | `openai/gpt-oss-120b` (optional) |
| `PORT` | Render khud deta hai |

## Render deploy
1. GitHub repo banao, saari files daalo (same folder structure)
2. Render → **New → Web Service** → repo select
3. Runtime: **Docker** (Dockerfile khud detect hoga)
4. Environment me `GROQ_API_KEY` add karo
5. Deploy → URL khulega

## Local build (Docker)
```
docker build -t groqchat .
docker run -p 8080:8080 -e GROQ_API_KEY=gsk_xxx groqchat
```

## Local build (bina Docker)
Debian/Ubuntu pe:
```
sudo apt install build-essential cmake libcurl4-openssl-dev libasio-dev nlohmann-json3-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
GROQ_API_KEY=gsk_xxx ./build/server
```
Phir browser me `http://localhost:8080`.

## Limits (honest)
- PDF export me sirf Latin text aata hai (Helvetica). Hindi/Devanagari ke liye **HTML** ya **TXT** download use karo.
- Groq text-only model hai, isliye "image" ka matlab **SVG** hai (real .svg file), photo nahi.
- Files memory me rehti hain, server restart pe chali jaati hain. Bade traffic ke liye disk/DB chahiye.
- Rate limit: Groq free plan ~10 req/min, 100 req/day per organization.
