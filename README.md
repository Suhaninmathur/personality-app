# 🌟 Personality Development App

A C++ web application built with [Crow](https://crowcpp.org/) that generates personalised personality development tips.

## Project Structure

```
personality-app/
├── src/
│   └── main.cpp          # Crow web server + logic
├── CMakeLists.txt        # CMake build config
├── Dockerfile            # Multi-stage Docker build
├── .dockerignore
├── .gitignore
├── render.yaml           # Render deployment config
└── README.md
```

## Running Locally

### With Docker (recommended)
```bash
docker build -t personality-app .
docker run -p 8080:8080 -e PORT=8080 personality-app
```
Open http://localhost:8080

### Without Docker
**Requirements:** CMake ≥ 3.14, GCC/Clang, git, libasio-dev

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
PORT=8080 ./build/personality_app
```

## Deploy to Render

1. Push this repo to GitHub
2. Go to [render.com](https://render.com) → **New → Web Service**
3. Connect your GitHub repo
4. Render auto-detects the `render.yaml` → click **Deploy**
5. Your app will be live at `https://<your-app>.onrender.com`

> **Note:** Render free tier spins down after inactivity. First request after sleep may take ~30 s.

## API Endpoints

| Method | Path | Description |
|--------|------|-------------|
| GET | `/` | HTML form |
| POST | `/generate` | Returns tips page |
| GET | `/health` | Health check (used by Render) |
