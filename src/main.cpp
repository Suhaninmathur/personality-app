#include "crow.h"
#include <vector>
#include <ctime>
#include <cstdlib>
#include <string>
#include <sstream>

// Personality tips
std::vector<std::string> tips = {
    "Practice daily meditation to improve focus.",
    "Develop strong communication skills.",
    "Read books to expand your knowledge.",
    "Build self-confidence through positive thinking.",
    "Improve time management habits.",
    "Learn leadership and teamwork skills.",
    "Maintain a healthy lifestyle.",
    "Practice gratitude and kindness.",
    "Stay curious and keep learning new things.",
    "Develop problem-solving abilities."
};

std::vector<std::string> generateTips(const std::string& name) {
    srand((unsigned int)(time(0)) + (unsigned int)(name.length()));
    std::vector<std::string> selected;
    std::vector<int> usedIndices;

    while ((int)selected.size() < 4) {
        int index = rand() % (int)tips.size();
        bool alreadyUsed = false;
        for (int idx : usedIndices) {
            if (idx == index) { alreadyUsed = true; break; }
        }
        if (!alreadyUsed) {
            selected.push_back(tips[index]);
            usedIndices.push_back(index);
        }
    }
    return selected;
}

int main() {
    crow::SimpleApp app;

    // CORS middleware helper
    auto addCORS = [](crow::response& res) {
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
    };

    // Handle OPTIONS preflight for all routes
    CROW_ROUTE(app, "/").methods("OPTIONS"_method)([&addCORS]() {
        crow::response res(204);
        addCORS(res);
        return res;
    });
    CROW_ROUTE(app, "/generate").methods("OPTIONS"_method)([&addCORS]() {
        crow::response res(204);
        addCORS(res);
        return res;
    });
    CROW_ROUTE(app, "/health").methods("OPTIONS"_method)([&addCORS]() {
        crow::response res(204);
        addCORS(res);
        return res;
    });

    // Health check for Render
    CROW_ROUTE(app, "/health")([&addCORS]() {
        crow::response res(200, "OK");
        addCORS(res);
        return res;
    });

    // Serve the HTML form at root
    CROW_ROUTE(app, "/").methods("GET"_method)([&]() {
        std::string html = R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Personality Development</title>
    <style>
        * { box-sizing: border-box; margin: 0; padding: 0; }
        body {
            font-family: 'Segoe UI', sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            display: flex;
            align-items: center;
            justify-content: center;
            padding: 20px;
        }
        .card {
            background: white;
            border-radius: 16px;
            padding: 40px;
            max-width: 480px;
            width: 100%;
            box-shadow: 0 20px 60px rgba(0,0,0,0.2);
        }
        h1 {
            color: #4a3f8f;
            font-size: 1.8rem;
            margin-bottom: 8px;
            text-align: center;
        }
        p.subtitle {
            text-align: center;
            color: #888;
            margin-bottom: 28px;
            font-size: 0.95rem;
        }
        label {
            display: block;
            font-weight: 600;
            color: #333;
            margin-bottom: 6px;
            font-size: 0.9rem;
        }
        input {
            width: 100%;
            padding: 12px 16px;
            border: 2px solid #e0e0e0;
            border-radius: 8px;
            font-size: 1rem;
            margin-bottom: 18px;
            transition: border-color 0.2s;
            outline: none;
        }
        input:focus { border-color: #667eea; }
        button {
            width: 100%;
            padding: 14px;
            background: linear-gradient(135deg, #667eea, #764ba2);
            color: white;
            border: none;
            border-radius: 8px;
            font-size: 1.05rem;
            font-weight: 600;
            cursor: pointer;
            transition: opacity 0.2s;
        }
        button:hover { opacity: 0.9; }
    </style>
</head>
<body>
    <div class="card">
        <h1>🌟 Personality Dev</h1>
        <p class="subtitle">Get personalised growth tips just for you</p>
        <form action="/generate" method="POST">
            <label for="name">Full Name</label>
            <input type="text" id="name" name="name" placeholder="e.g. Priya Sharma" required>

            <label for="dob">Date of Birth</label>
            <input type="text" id="dob" name="dob" placeholder="DD-MM-YYYY" required>

            <label for="place">Place of Birth</label>
            <input type="text" id="place" name="place" placeholder="e.g. Mumbai" required>

            <button type="submit">Get My Tips ✨</button>
        </form>
    </div>
</body>
</html>
)";
        crow::response res(html);
        res.add_header("Content-Type", "text/html");
        addCORS(res);
        return res;
    });

    // Handle form POST
    CROW_ROUTE(app, "/generate").methods("POST"_method)([&](const crow::request& req) {
        // Parse URL-encoded form body
        auto body = req.body;
        std::string name, dob, place;

        // Simple URL decode helper
        auto urlDecode = [](const std::string& s) -> std::string {
            std::string result;
            for (size_t i = 0; i < s.size(); ++i) {
                if (s[i] == '+') {
                    result += ' ';
                } else if (s[i] == '%' && i + 2 < s.size()) {
                    int val = 0;
                    std::istringstream ss(s.substr(i + 1, 2));
                    ss >> std::hex >> val;
                    result += static_cast<char>(val);
                    i += 2;
                } else {
                    result += s[i];
                }
            }
            return result;
        };

        // Parse key=value&key=value
        std::istringstream stream(body);
        std::string token;
        while (std::getline(stream, token, '&')) {
            auto eq = token.find('=');
            if (eq != std::string::npos) {
                std::string key = token.substr(0, eq);
                std::string val = urlDecode(token.substr(eq + 1));
                if (key == "name")  name  = val;
                if (key == "dob")   dob   = val;
                if (key == "place") place = val;
            }
        }

        if (name.empty()) {
            crow::response errRes(400, "Missing name field");
            addCORS(errRes);
            return errRes;
        }

        auto selectedTips = generateTips(name);

        std::string tipsHtml;
        for (size_t i = 0; i < selectedTips.size(); i++) {
            tipsHtml += "<li>" + selectedTips[i] + "</li>\n";
        }

        std::string html = R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Your Results</title>
    <style>
        * { box-sizing: border-box; margin: 0; padding: 0; }
        body {
            font-family: 'Segoe UI', sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            display: flex;
            align-items: center;
            justify-content: center;
            padding: 20px;
        }
        .card {
            background: white;
            border-radius: 16px;
            padding: 40px;
            max-width: 520px;
            width: 100%;
            box-shadow: 0 20px 60px rgba(0,0,0,0.2);
        }
        h1 { color: #4a3f8f; margin-bottom: 6px; }
        .meta { color: #888; font-size: 0.88rem; margin-bottom: 24px; }
        h2 { color: #333; font-size: 1.1rem; margin-bottom: 14px; }
        ul { list-style: none; padding: 0; }
        ul li {
            background: #f5f3ff;
            border-left: 4px solid #764ba2;
            padding: 12px 16px;
            border-radius: 6px;
            margin-bottom: 10px;
            font-size: 0.95rem;
            color: #333;
        }
        .message {
            margin-top: 24px;
            background: linear-gradient(135deg, #667eea22, #764ba222);
            border-radius: 10px;
            padding: 18px;
            font-size: 0.95rem;
            color: #444;
            line-height: 1.6;
        }
        a {
            display: inline-block;
            margin-top: 28px;
            padding: 12px 28px;
            background: linear-gradient(135deg, #667eea, #764ba2);
            color: white;
            border-radius: 8px;
            text-decoration: none;
            font-weight: 600;
            font-size: 0.95rem;
        }
        a:hover { opacity: 0.9; }
    </style>
</head>
<body>
    <div class="card">
        <h1>🌟 )" + name + R"('s Results</h1>
        <p class="meta">📅 )" + dob + R"( &nbsp;|&nbsp; 📍 )" + place + R"(</p>

        <h2>Your Personalised Growth Tips</h2>
        <ul>
)" + tipsHtml + R"(        </ul>

        <div class="message">
            💬 <strong>Dear )" + name + R"(,</strong> focus on self-growth and believe in your potential.
            Every day is a new opportunity to become better!
        </div>

        <a href="/">← Try Again</a>
    </div>
</body>
</html>
)";
        crow::response res(html);
        res.add_header("Content-Type", "text/html");
        addCORS(res);
        return res;
    });

    // Read PORT from environment (required by Render)
    char* portEnv = getenv("PORT");
    int port = portEnv ? std::stoi(portEnv) : 8080;

    app.port(port).multithreaded().run();
    return 0;
}