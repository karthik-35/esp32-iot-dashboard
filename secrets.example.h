#pragma once

// Copy to secrets.h, which is ignored by Git. Never commit actual credentials.
static const char* ssid = "";
static const char* password = "";
static const char* mqtt_server = "";
static const char* mqtt_user = "";
static const char* mqtt_pass = "";

// Supply the trusted root CA PEM for YOUR broker, obtained from its provider.
// This is intentionally empty: no certificate is bundled or fabricated.
// The sketch refuses to connect until this is configured.
static const char* mqtt_root_ca = "";
