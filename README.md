# AI Auto Decorator (Geode-Mod)

Dekoriert Geometry-Dash-Levels im Editor per KI. Du gibst einen Style ein
(z. B. "gothic", "neon", "nature"), die KI erzeugt passende Objekte.

## Aufbau

- `src/main.cpp`: Geode-Mod (Editor-Button, Style-Abfrage, Anfrage, Platzierung)
- `proxy/server.js`: Node.js-Proxy, hält den OpenRouter-Key und ruft das Modell auf
- `.github/workflows/build.yml`: baut die `.geode`-Datei automatisch

## Proxy einrichten

1. Node.js 18 oder neuer installieren.
2. In `proxy/` die Datei `.env.example` nach `.env` kopieren und `OPENROUTER_API_KEY` eintragen.
3. Starten:
   ```
   cd proxy
   export OPENROUTER_API_KEY=sk-or-...   # oder Variable setzen
   node server.js
   ```
4. Den Proxy öffentlich erreichbar machen, z. B. auf Render, Railway, Fly.io oder einem eigenen Server.
   Die URL trägst du in `src/main.cpp` bei `AI_ENDPOINT` ein.

Den OpenRouter-Key niemals in die Mod oder ins Repo schreiben.

## Mod bauen

1. Dieses Repo auf GitHub hochladen.
2. Der Workflow "Build Geode Mod" läuft automatisch bei jedem Push.
3. Die fertige `.geode`-Datei gibt es unter den Artifacts des Workflow-Laufs.
4. Die Datei in `%LOCALAPPDATA%\GeometryDash\geode\mods\` kopieren.

## Offene Punkte (vor dem ersten Build)

- `src/main.cpp`: Style-Eingabe-Popup (`geode::TextInput`) fehlt noch, aktuell ist "gothic" fest hinterlegt.
- `src/main.cpp`: Button in der Editor-UI fehlt noch.
- `src/main.cpp`: Platzierung der Objekte aus der JSON-Antwort fehlt noch.
- `proxy/server.js`: `ALLOWED_IDS` durch echte Objekt-IDs ersetzen.
- `mod.json`: `id`, `developer` und `geode`-Version anpassen (Version am besten aus `geode new` übernehmen).
- Die Geode-API-Namen in `main.cpp` vor dem ersten Build mit den aktuellen Docs abgleichen.
