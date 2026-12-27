#ifndef APPS_H
#define APPS_H

struct App {
  const char* name;
  const char* appCommand;   // Win+R app command (Long press)
  const char* siteCommand;  // URL (Short press)
};

App apps[] = {
  {"Spotify", "spotify:", "https://open.spotify.com"},
  {"YouTube", "https://www.youtube.com", "https://www.youtube.com"},
  {"ChatGPT", "https://chatgpt.com", "https://chatgpt.com"},
  {"Discord", "discord:", "https://discord.com"},
  {"Gmail", "https://mail.google.com", "https://mail.google.com"},
  {"Steam", "steam://", "steam://"},
  {"VSCode", "Code", "Code"},
  {"Maker World", "https://makerworld.com", "https://makerworld.com"},
  {"Bambu Studio", "\"C:\\Program Files\\Bambu Studio\\bambu-studio.exe\"", "https://bambulab.com"},
  {"Whatsapp", "whatsapp:", "https://web.whatsapp.com"}
};

int totalApps = sizeof(apps) / sizeof(App);

#endif
