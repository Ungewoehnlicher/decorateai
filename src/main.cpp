#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

// URL des Node.js-Proxys (siehe proxy/). Der OpenRouter-Key liegt NUR dort, nie in der Mod.
static constexpr auto AI_ENDPOINT = "https://dein-proxy.example.com/decorate";

// Einfaches Escaping, damit der Style sicher ins JSON passt
static std::string jsonEscape(std::string const& s) {
    std::string out;
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:   out += c;
        }
    }
    return out;
}

// Schritt 4: KI-Antwort in den Editor übernehmen
static void placeObjects(LevelEditorLayer* editor, std::string const& jsonText) {
    // TODO: JSON parsen (matjson), dann für jedes Objekt in "objects"
    // (id, x, y, rotation) ein GameObject erzeugen und in den Editor einfügen.
    log::info("KI-Antwort erhalten ({} Zeichen)", jsonText.size());
}

// Schritt 2 und 3: Anfrage an den Proxy senden
static void requestDecoration(LevelEditorLayer* editor, std::string const& style) {
    std::string body = fmt::format(R"({{"style":"{}"}})", jsonEscape(style));

    auto req = web::WebRequest();
    req.header("Content-Type", "application/json");
    req.body(body);

    auto fut = req.post(AI_ENDPOINT);
    fut.listen([editor](web::WebResponse* res) {
        if (!res->ok()) {
            log::error("Anfrage fehlgeschlagen: HTTP {}", res->code());
            return;
        }
        placeObjects(editor, res->string().unwrapOr(""));
    });
}

// Schritt 1: Style abfragen
// TODO: Eingabe-Popup mit geode::TextInput bauen. Bis dahin ist der Style fest hinterlegt.
static void askStyle(LevelEditorLayer* editor) {
    requestDecoration(editor, "gothic");
}

// Button in die Editor-UI einhängen
class $modify(AutoDecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;
        // TODO: Button "AI" anlegen (CCMenuItemSpriteExtra mit onDecorate als Callback)
        // und in ein passendes Menü der EditorUI einhängen.
        return true;
    }

    void onDecorate(CCObject*) {
        askStyle(static_cast<LevelEditorLayer*>(this->m_editorLayer));
    }
};
