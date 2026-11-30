// Textmenue in der Konsole (seriell und Web-Konsole): Befehl 'menu'.
// Wird von main.cpp nach den Firewall-/MQTT-/Display-Variablen eingebunden (eine Uebersetzungseinheit).
#pragma once
#include <functional>

typedef void (*MenuPage)();
std::function<void(const String &)> menuHandler;  // gesetzt = Menue aktiv, bekommt die naechste Eingabezeile

bool menuActive() { return static_cast<bool>(menuHandler); }
void menuInput(const String &in) {
  auto handler = menuHandler;
  menuHandler = nullptr;  // jede Seite setzt den naechsten Handler selbst; sonst ist das Menue beendet
  handler(in);
}

void menuMain();

void menuKey(const char *prompt, std::function<void(const String &)> next) {
  con.print(prompt);
  menuHandler = next;
}

// Wert abfragen; "-" bricht ab. Der Rueckruf muss danach selbst eine Seite aufrufen.
void menuAsk(const char *prompt, MenuPage back, std::function<void(const String &)> next) {
  con.printf(CT("%s ('-' = abbrechen): ", "%s ('-' = cancel): "), prompt);
  menuHandler = [back, next](const String &in) {
    if (in == "-") back();
    else next(in);
  };
}

void menuRun(const String &command) {
  menuHandler = nullptr;
  runConsoleCommand(command);
}

const char *onOff(bool value) { return value ? CT("an", "on") : CT("aus", "off"); }

// --- Betriebsart ------------------------------------------------------------

void menuMode() {
  con.printf(CT("\n--- Betriebsart: %s ---\n 1 nat\n 2 bridge\n 3 apnat\n 4 apbridge\n 0 zurueck\n", "\n--- Mode: %s ---\n 1 nat\n 2 bridge\n 3 apnat\n 4 apbridge\n 0 back\n"), modeKey().c_str());
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    static const char *const names[] = {"nat", "bridge", "apnat", "apbridge"};
    const int n = in.toInt();
    if (in == "0") return menuMain();
    if (n >= 1 && n <= 4) menuRun(String("mode ") + names[n - 1]);
    menuMode();
  });
}

// --- WLAN-Scan ----------------------------------------------------------------------

String menuScanNames[20];
int menuScanCount = 0;

void menuWifi();
void menuScan() {
  con.println(CT("Suche nach WLANs (dauert einige Sekunden) ...", "Scanning for WiFi networks (takes a few seconds) ..."));
  if (!wifiConnected && !routerSsid.isEmpty()) {  // laufende Verbindungsversuche lehnen den Scan ab
    WiFi.setAutoReconnect(false);
    WiFi.disconnect(false, false);
    scanPausedConnect = true;
    delay(200);
  }
  WiFi.scanDelete();
  int found = WiFi.scanNetworks(false, true);
  if (found == WIFI_SCAN_FAILED) {
    delay(500);
    found = WiFi.scanNetworks(false, true);
  }
  menuScanCount = 0;
  if (found < 0) {
    con.println(CT("Fehler: Die WLAN-Suche ist fehlgeschlagen.", "Error: The WiFi scan failed."));
  } else if (found == 0) {
    con.println(CT("Keine WLANs gefunden.", "No WiFi networks found."));
  } else {
    for (int i = 0; i < found && menuScanCount < 20; ++i) {
      const String ssid = WiFi.SSID(i);
      bool duplicate = ssid.isEmpty();  // gleiche SSID mehrfach (Mesh/Repeater): nur den staerksten Eintrag zeigen
      for (int j = 0; j < i && !duplicate; ++j) duplicate = WiFi.SSID(j) == ssid && WiFi.RSSI(j) >= WiFi.RSSI(i);
      if (duplicate) continue;
      menuScanNames[menuScanCount++] = ssid;
      con.printf(CT(" %2d. %-32s %3d%%  Kanal %2d  %s\n", " %2d. %-32s %3d%%  channel %2d  %s\n"), menuScanCount, ssid.c_str(), constrain((WiFi.RSSI(i) + 90) * 100 / 60, 0, 100), WiFi.channel(i),
                 WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? CT("offen", "open") : CT("gesichert", "secured"));
    }
  }
  WiFi.scanDelete();
  resumeRouterConnection();
  if (menuScanCount == 0) return menuWifi();
  menuAsk(CT("Nummer des WLANs, das als Router-WLAN gesetzt wird", "Number of the network to use as router WiFi"), menuWifi, [](const String &which) {
    const int at = which.toInt() - 1;
    if (at < 0 || at >= menuScanCount) {
      con.println(CT("Fehler: Diese Nummer gibt es nicht.", "Error: No such number."));
      return menuWifi();
    }
    const String name = menuScanNames[at];
    menuAsk(CT("Passwort des WLANs", "Password of the network"), menuWifi, [name](const String &pass) {
      menuRun("wifi " + name + " " + pass);
      menuWifi();
    });
  });
}

// --- WLAN ---------------------------------------------------------------------

void menuWifi() {
  con.println(CT("\n--- WLAN ---", "\n--- WiFi ---"));
  con.printf(CT(" Router-WLAN : %s (%s)\n", " Router WiFi : %s (%s)\n"), routerSsid.isEmpty() ? CT("nicht eingerichtet", "not set up") : routerSsid.c_str(), wifiConnected ? CT("verbunden", "connected") : CT("nicht verbunden", "not connected"));
  con.printf(CT(" WLAN Bridge : \"%s\", %s\n", " Bridge WiFi : \"%s\", %s\n"), apSsid.c_str(), setupApPassword.isEmpty() ? (apOpenChosen ? CT("offen (bewusst)", "open (intentional)") : CT("KEIN Passwort", "NO password")) : CT("Passwort gesetzt", "password set"));
  con.println(CT(" 1 Router-WLAN setzen\n 2 WLAN der Bridge setzen\n 3 WLAN der Bridge offen lassen\n 4 Nach WLANs suchen und eines als Router-WLAN waehlen\n 0 zurueck", " 1 Set router WiFi\n 2 Set bridge WiFi\n 3 Leave bridge WiFi open\n 4 Scan for WiFi networks and pick one as router WiFi\n 0 back"));
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    if (in == "0") return menuMain();
    if (in == "4") return menuScan();
    if (in == "1") {
      menuAsk(CT("Router-WLAN Name", "Router WiFi name"), menuWifi, [](const String &name) {
        menuAsk(CT("Router-WLAN Passwort", "Router WiFi password"), menuWifi, [name](const String &pass) {
          menuRun("wifi " + name + " " + pass);
          menuWifi();
        });
      });
    } else if (in == "2") {
      menuAsk(CT("Name des Bridge-WLAN", "Name of the bridge WiFi"), menuWifi, [](const String &name) {
        menuAsk(CT("Passwort (8-63 Zeichen, ohne Leerzeichen)", "Password (8-63 characters, no spaces)"), menuWifi, [name](const String &pass) {
          menuRun("ap " + name + " " + pass);
          menuWifi();
        });
      });
    } else {
      if (in == "3") menuRun("ap open");
      menuWifi();
    }
  });
}

// --- Web-Passwort --------------------------------------------------------------

void menuWebPass() {
  con.printf(CT("\n--- Web-Passwort: %s ---\n 1 Passwort setzen\n 2 Passwortschutz entfernen\n 0 zurueck\n", "\n--- Web password: %s ---\n 1 Set password\n 2 Remove password protection\n 0 back\n"), webPasswordSet() ? CT("gesetzt", "set") : CT("KEIN Schutz", "NO protection"));
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    if (in == "0") return menuMain();
    if (in == "2") {
      setWebPassword("");
      con.println(CT("Passwortschutz entfernt.", "Password protection removed."));
      return menuWebPass();
    }
    if (in != "1") return menuWebPass();
    menuAsk(CT("Neues Passwort (8-63 Zeichen)", "New password (8-63 characters)"), menuWebPass, [](const String &first) {
      menuAsk(CT("Passwort wiederholen", "Repeat password"), menuWebPass, [first](const String &second) {
        if (first != second) con.println(CT("Fehler: Die Eingaben stimmen nicht ueberein.", "Error: The entries do not match."));
        else if (!isValidWifiPassword(first)) con.println(CT("Fehler: 8 bis 63 Zeichen, nur ASCII.", "Error: 8 to 63 characters, ASCII only."));
        else {
          setWebPassword(first);
          con.println(CT("Passwort gespeichert (andere Browser muessen sich neu anmelden).", "Password saved (other browsers have to log in again)."));
        }
        menuWebPass();
      });
    });
  });
}

// --- Firewall --------------------------------------------------------------------

void menuFirewall() {
  con.printf(CT("\n--- Firewall: %s ---\n", "\n--- Firewall: %s ---\n"), fwEnabled ? CT("AKTIV", "ACTIVE") : CT("aus", "off"));
  con.printf(CT(" 1 Firewall                          [%s]\n", " 1 Firewall                          [%s]\n"), onOff(fwEnabled));
  con.printf(CT(" 2 Standardaktion                    [%s]\n", " 2 Default action                   [%s]\n"), fwDefaultBlock ? CT("sperren", "block") : CT("erlauben", "allow"));
  con.printf(CT(" 3 Nur Internet, kein Heimnetz       [%s]\n", " 3 Internet only, no home network  [%s]\n"), onOff(fwNoHome));
  con.printf(CT(" 4 Webinterface der Bridge sperren   [%s]\n", " 4 Block the bridge web interface  [%s]\n"), onOff(fwNoAdmin));
  con.printf(CT(" 5 WLAN-Geraete voneinander trennen  [%s]\n", " 5 Isolate WiFi devices           [%s]\n"), onOff(fwIsolate));
  con.printf(CT(" 6 MAC-Filter (nur Liste erlaubt)    [%s]\n", " 6 MAC filter (list only)          [%s]\n"), onOff(fwMacFilter));
  con.printf(CT(" Regeln (%d von %d):\n", " Rules (%d of %d):\n"), fwRuleCount, FW_MAX_RULES);
  for (int i = 0; i < fwRuleCount; ++i) {
    const FwRule &r = fwRules[i];
    const char *const protos[] = {CT("alle", "any"), "tcp", "udp", "icmp"};
    const String ports = fwPortText(r);
    con.printf(CT("   %2d. %s %-6s %-5s %s%s%s  (%lu Treffer)\n", "   %2d. %s %-6s %-5s %s%s%s  (%lu hits)\n"), i + 1, r.enabled ? CT("an ", "on ") : CT("aus", "off"), r.block ? CT("sperre", "block") : CT("erlaub", "allow"), protos[r.proto & 3],
               fwTargetText(r).c_str(), ports.isEmpty() ? "" : CT(" Port ", " port "), ports.c_str(), static_cast<unsigned long>(fwHits[i]));
  }
  con.printf(CT(" MAC-Liste (%d von %d):", " MAC list (%d of %d):"), fwMacCount, FW_MAX_MACS);
  for (int i = 0; i < fwMacCount; ++i) con.printf(" %s", macToString(fwMacs[i]).c_str());
  con.println();
  con.println(CT(" 7 Regel hinzufuegen   8 Regel loeschen   9 Regel an/aus\n 10 MAC hinzufuegen    11 MAC loeschen    0 zurueck", " 7 Add rule   8 Delete rule   9 Rule on/off\n 10 Add MAC   11 Delete MAC   0 back"));
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    const int n = in.toInt();
    if (in == "0") return menuMain();
    if (n >= 1 && n <= 5) {
      portENTER_CRITICAL(&fwLock);
      if (n == 1) fwEnabled = !fwEnabled;
      else if (n == 2) fwDefaultBlock = !fwDefaultBlock;
      else if (n == 3) fwNoHome = !fwNoHome;
      else if (n == 4) fwNoAdmin = !fwNoAdmin;
      else fwIsolate = !fwIsolate;
      portEXIT_CRITICAL(&fwLock);
      fwSave();
    } else if (n == 6) {
      if (!fwMacFilter && isApMode() && fwMacCount == 0) con.println(CT("Fehler: Der MAC-Filter braucht mindestens eine Adresse (Punkt 10).", "Error: The MAC filter needs at least one address (item 10)."));
      else {
        fwMacFilter = !fwMacFilter;
        fwSave();
      }
    } else if (n == 7) {
      if (fwRuleCount >= FW_MAX_RULES) {
        con.println(CT("Fehler: Regelliste voll.", "Error: Rule list full."));
        return menuFirewall();
      }
      menuAsk(CT("Ziel (z. B. 192.168.1.10, 192.168.1.0/24 oder *)", "Target (e.g. 192.168.1.10, 192.168.1.0/24 or *)"), menuFirewall, [](const String &target) {
        FwRule rule{};
        if (!fwParseTarget(target, rule.net, rule.prefix)) {
          con.println(CT("Fehler: Ziel ungueltig.", "Error: Invalid target."));
          return menuFirewall();
        }
        menuAsk(CT("Protokoll (tcp, udp, icmp oder alle)", "Protocol (tcp, udp, icmp or any)"), menuFirewall, [rule](const String &proto) mutable {
          rule.proto = proto == "tcp" ? FW_TCP : proto == "udp" ? FW_UDP : proto == "icmp" ? FW_ICMP : FW_ANY;
          menuAsk(CT("Port (z. B. 443 oder 1000-2000, * = alle)", "Port (e.g. 443 or 1000-2000, * = all)"), menuFirewall, [rule](const String &portText) mutable {
            if (!fwParsePorts(portText == "*" ? String() : portText, rule.portFrom, rule.portTo)) {
              con.println(CT("Fehler: Port ungueltig (1-65535).", "Error: Invalid port (1-65535)."));
              return menuFirewall();
            }
            if (rule.portFrom != 0 && rule.proto == FW_ICMP) {
              con.println(CT("Fehler: ICMP hat keine Ports.", "Error: ICMP has no ports."));
              return menuFirewall();
            }
            menuAsk(CT("Aktion (sperren oder erlauben)", "Action (block or allow)"), menuFirewall, [rule](const String &action) mutable {
              rule.block = !(action == CT("erlauben", "allow") || action == "allow");
              rule.enabled = 1;
              portENTER_CRITICAL(&fwLock);
              fwRules[fwRuleCount] = rule;
              fwHits[fwRuleCount] = 0;
              ++fwRuleCount;
              portEXIT_CRITICAL(&fwLock);
              fwSave();
              con.println(CT("Regel gespeichert (sie gilt sofort).", "Rule saved (it applies immediately)."));
              menuFirewall();
            });
          });
        });
      });
      return;
    } else if (n == 8 || n == 9) {
      menuAsk(n == 8 ? CT("Nummer der Regel, die geloescht wird", "Number of the rule to delete") : CT("Nummer der Regel zum Umschalten", "Number of the rule to switch"), menuFirewall, [n](const String &which) {
        const int at = which.toInt() - 1;
        if (at < 0 || at >= fwRuleCount) {
          con.println(CT("Fehler: Diese Regel gibt es nicht.", "Error: No such rule."));
          return menuFirewall();
        }
        portENTER_CRITICAL(&fwLock);
        if (n == 9) {
          fwRules[at].enabled = !fwRules[at].enabled;
        } else {
          for (int i = at; i < fwRuleCount - 1; ++i) {
            fwRules[i] = fwRules[i + 1];
            fwHits[i] = fwHits[i + 1];
          }
          --fwRuleCount;
        }
        portEXIT_CRITICAL(&fwLock);
        fwSave();
        menuFirewall();
      });
      return;
    } else if (n == 10) {
      menuAsk(CT("MAC-Adresse (aa:bb:cc:dd:ee:ff)", "MAC address (aa:bb:cc:dd:ee:ff)"), menuFirewall, [](const String &text) {
        uint8_t mac[6];
        if (!fwParseMac(text, mac)) con.println(CT("Fehler: MAC-Adresse ungueltig.", "Error: Invalid MAC address."));
        else if (fwMacCount >= FW_MAX_MACS) con.println(CT("Fehler: Maximal 16 MAC-Adressen.", "Error: At most 16 MAC addresses."));
        else {
          portENTER_CRITICAL(&fwLock);
          memcpy(fwMacs[fwMacCount++], mac, 6);
          portEXIT_CRITICAL(&fwLock);
          fwSave();
        }
        menuFirewall();
      });
      return;
    } else if (n == 11) {
      menuAsk(CT("Nummer der MAC-Adresse (1 = erste)", "Number of the MAC address (1 = first)"), menuFirewall, [](const String &which) {
        const int at = which.toInt() - 1;
        if (at < 0 || at >= fwMacCount) {
          con.println(CT("Fehler: Diese Adresse gibt es nicht.", "Error: No such address."));
        } else if (fwEnabled && fwMacFilter && isApMode() && fwMacCount == 1) {
          con.println(CT("Fehler: Die letzte Adresse bleibt, solange der MAC-Filter aktiv ist.", "Error: The last address stays while the MAC filter is active."));
        } else {
          portENTER_CRITICAL(&fwLock);
          memmove(fwMacs[at], fwMacs[at + 1], (fwMacCount - at - 1) * 6);
          --fwMacCount;
          portEXIT_CRITICAL(&fwLock);
          fwSave();
        }
        menuFirewall();
      });
      return;
    }
    menuFirewall();
  });
}

// --- Display ---------------------------------------------------------------------

struct MenuBool { const char *de, *en; bool *value; const char *key; };
struct MenuNum { const char *de, *en; uint8_t *value; uint8_t lo, hi; const char *key; };
const MenuBool menuDispBools[] = {
  {"Display an", "Display on", &displayOn, "disp_on"},
  {"Nach 1 Minute abdunkeln", "Dim after 1 minute", &displayDim, "disp_dim"},
  {"Ereignisse kurz einblenden", "Show events briefly", &displayEvents, "disp_evt"},
  {"WLAN-QR-Code anzeigen", "Show WiFi QR code", &displayQr, "disp_qr"},
  {"Taster am Gehaeuse", "Button on the case", &buttonEnabled, "btn_on"},
  {"Nachtmodus", "Night mode", &nightOn, "night_on"},
};
const MenuNum menuDispNums[] = {
  {"Helligkeit % (10-100)", "Brightness % (10-100)", &displayBrightness, 10, 100, "disp_bri"},
  {"Seite (0 wechseln,1 Web,2 LAN,3 WLAN,4 System,5 Heute,6 QR)", "Page (0 rotate,1 web,2 LAN,3 WiFi,4 system,5 today,6 QR)", &displayPageMode, 0, 6, "disp_page"},
  {"Sekunden pro Seite (2-60)", "Seconds per page (2-60)", &displayInterval, 2, 60, "disp_int"},
  {"Zeitzone (0 Berlin,1 London,2 UTC,3 USA Ost)", "Time zone (0 Berlin,1 London,2 UTC,3 US East)", &timeZone, 0, static_cast<uint8_t>(TZ_COUNT - 1), "tz"},
  {"Nachtaktion (0 Display aus, 1 abdunkeln)", "Night action (0 display off, 1 dim)", &nightAction, 0, 1, "night_act"},
};
constexpr int MENU_DISP_BOOLS = sizeof(menuDispBools) / sizeof(menuDispBools[0]);
constexpr int MENU_DISP_NUMS = sizeof(menuDispNums) / sizeof(menuDispNums[0]);

String menuClock(uint16_t minutes) {
  char text[8];
  snprintf(text, sizeof(text), "%02u:%02u", minutes / 60, minutes % 60);
  return text;
}

void menuDisplay() {
  con.println(CT("\n--- Display ---", "\n--- Display ---"));
  for (int i = 0; i < MENU_DISP_BOOLS; ++i) con.printf(" %2d %-42s [%s]\n", i + 1, CT(menuDispBools[i].de, menuDispBools[i].en), onOff(*menuDispBools[i].value));
  for (int i = 0; i < MENU_DISP_NUMS; ++i) con.printf(" %2d %-42s [%u]\n", MENU_DISP_BOOLS + i + 1, CT(menuDispNums[i].de, menuDispNums[i].en), *menuDispNums[i].value);
  const int fromItem = MENU_DISP_BOOLS + MENU_DISP_NUMS + 1;
  con.printf(CT(" %2d Nachtmodus von (HH:MM)                    [%s]\n", " %2d Night mode from (HH:MM)                  [%s]\n"), fromItem, menuClock(nightFrom).c_str());
  con.printf(CT(" %2d Nachtmodus bis (HH:MM)                    [%s]\n", " %2d Night mode until (HH:MM)                 [%s]\n"), fromItem + 1, menuClock(nightTo).c_str());
  con.println(CT("  0 zurueck", "  0 back"));
  menuKey(CT("Auswahl: ", "Choice: "), [fromItem](const String &in) {
    const int n = in.toInt();
    if (in == "0") return menuMain();
    if (n >= 1 && n <= MENU_DISP_BOOLS) {
      const MenuBool &item = menuDispBools[n - 1];
      *item.value = !*item.value;
      preferences.putBool(item.key, *item.value);
      if (item.value == &buttonEnabled && buttonEnabled) pinMode(BUTTON_PIN, INPUT);
      if (item.value == &displayOn && displayOn) displayWake();
    } else if (n > MENU_DISP_BOOLS && n < fromItem) {
      const int at = n - MENU_DISP_BOOLS - 1;
      const MenuNum &item = menuDispNums[at];
      char prompt[48];
      snprintf(prompt, sizeof(prompt), CT("Neuer Wert (%u-%u)", "New value (%u-%u)"), item.lo, item.hi);
      return menuAsk(prompt, menuDisplay, [at](const String &text) {
        const MenuNum &item = menuDispNums[at];
        const long value = text.toInt();
        if (value < item.lo || value > item.hi) {
          con.println(CT("Fehler: Wert ausserhalb des Bereichs.", "Error: Value out of range."));
          return menuDisplay();
        }
        *item.value = static_cast<uint8_t>(value);
        preferences.putUChar(item.key, *item.value);
        if (item.value == &displayBrightness && gfx != nullptr) gfx->setBrightness(displayBrightness);
        if (item.value == &timeZone) {
          setenv("TZ", TZ_RULES[timeZone], 1);
          tzset();
        }
        menuDisplay();
      });
    } else if (n == fromItem || n == fromItem + 1) {
      const bool isFrom = n == fromItem;
      return menuAsk(isFrom ? CT("Nachtmodus von (HH:MM)", "Night mode from (HH:MM)") : CT("Nachtmodus bis (HH:MM)", "Night mode until (HH:MM)"), menuDisplay, [isFrom](const String &text) {
        const int colon = text.indexOf(':');
        const long hours = colon < 1 ? -1 : text.substring(0, colon).toInt();
        const long minutes = colon < 1 ? -1 : text.substring(colon + 1).toInt();
        if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
          con.println(CT("Fehler: Uhrzeit als HH:MM eingeben, z. B. 22:30.", "Error: Enter the time as HH:MM, e.g. 22:30."));
          return menuDisplay();
        }
        const uint16_t value = static_cast<uint16_t>(hours * 60 + minutes);
        if (isFrom) {
          nightFrom = value;
          preferences.putUShort("night_from", nightFrom);
        } else {
          nightTo = value;
          preferences.putUShort("night_to", nightTo);
        }
        menuDisplay();
      });
    }
    menuDisplay();
  });
}

// --- MQTT / Home Assistant --------------------------------------------------------

void menuMqttApply() {
  mqttBase = mqttPrefix + "/" + mqttNodeId;
  if (mqtt.connected()) mqtt.publish(mqttBase + "/status", "offline", true);
  mqtt.stop();  // neu verbinden mit den neuen Einstellungen
  mqttNextTryMs = 0;
}

void menuMqtt() {
  con.printf(CT("\n--- MQTT / Home Assistant ---\n 1 MQTT                [%s]\n 2 Server              [%s]\n 3 Port                [%u]\n 4 Benutzer            [%s]\n 5 Passwort            [%s]\n 6 Themen-Praefix      [%s]\n 0 zurueck\n", "\n--- MQTT / Home Assistant ---\n 1 MQTT                [%s]\n 2 Server              [%s]\n 3 Port                [%u]\n 4 User                [%s]\n 5 Password            [%s]\n 6 Topic prefix        [%s]\n 0 back\n"),
             onOff(mqttEnabled), mqttHost.isEmpty() ? "-" : mqttHost.c_str(), mqttPort, mqttUser.isEmpty() ? "-" : mqttUser.c_str(), mqttPass.isEmpty() ? "-" : CT("gesetzt", "set"), mqttPrefix.c_str());
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    const int n = in.toInt();
    if (in == "0") return menuMain();
    if (n == 1) {
      mqttEnabled = !mqttEnabled;
      preferences.putBool("mq_on", mqttEnabled);
      menuMqttApply();
    } else if (n >= 2 && n <= 6) {
      const char *const prompts[] = {CT("Server (Name oder IP)", "Server (name or IP)"), "Port (1-65535)", CT("Benutzer", "User"), CT("Passwort", "Password"), CT("Themen-Praefix", "Topic prefix")};
      return menuAsk(prompts[n - 2], menuMqtt, [n](const String &text) {
        String value = text;
        value.replace("\"", "");
        value.replace("\\", "");
        if (n == 2) {
          mqttHost = value;
          preferences.putString("mq_host", mqttHost);
        } else if (n == 3) {
          const long port = value.toInt();
          mqttPort = (port >= 1 && port <= 65535) ? static_cast<uint16_t>(port) : 1883;
          preferences.putUShort("mq_port", mqttPort);
        } else if (n == 4) {
          mqttUser = value;
          preferences.putString("mq_user", mqttUser);
        } else if (n == 5) {
          mqttPass = text;
          preferences.putString("mq_pass", mqttPass);
        } else {
          value.replace("#", "");
          value.replace("+", "");
          value.replace(" ", "_");
          mqttPrefix = value.isEmpty() ? String("netbridge") : value;
          preferences.putString("mq_pre", mqttPrefix);
        }
        menuMqttApply();
        menuMqtt();
      });
    }
    menuMqtt();
  });
}

// --- WLAN-Geraete (Access-Point-Betriebsarten) ---------------------------------------

void menuClients() {
  if (!isApMode()) {
    con.println(CT("Geraete abmelden/sperren geht nur in den Access-Point-Betriebsarten.", "Disconnecting/blocking devices only works in the access point modes."));
    return menuMain();
  }
  static uint8_t macs[ESP_WIFI_MAX_CONN_NUM][6];
  static int count;
  wifi_sta_list_t list{};
  count = 0;
  if (esp_wifi_ap_get_sta_list(&list) == ESP_OK) {
    for (int i = 0; i < list.num && i < ESP_WIFI_MAX_CONN_NUM; ++i) memcpy(macs[count++], list.sta[i].mac, 6);
  }
  con.printf(CT("\n--- WLAN-Geraete: %d verbunden ---\n", "\n--- WiFi devices: %d connected ---\n"), count);
  for (int i = 0; i < count; ++i) con.printf(" %d. %s\n", i + 1, macToString(macs[i]).c_str());
  con.printf(CT(" Gesperrt (%d):\n", " Blocked (%d):\n"), blockCount);
  for (int i = 0; i < blockCount; ++i) con.printf(" %d. %s\n", i + 1, macToString(blockMacs[i]).c_str());
  con.println(CT(" k <Nr> abmelden   b <Nr> sperren   u <Nr> Sperre aufheben   0 zurueck", " k <no> disconnect   b <no> block   u <no> unblock   0 back"));
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    if (in == "0") return menuMain();
    const int n = in.substring(1).toInt() - 1;
    const char action = in.isEmpty() ? 0 : in[0];
    uint16_t aid = 0;
    if ((action == 'k' || action == 'b') && n >= 0 && n < count) {
      if (action == 'b' && !setMacBlocked(macs[n], true)) con.println(CT("Fehler: Sperrliste voll.", "Error: Block list full."));
      else if (action == 'k' && (esp_wifi_ap_get_sta_aid(macs[n], &aid) != ESP_OK || esp_wifi_deauth_sta(aid) != ESP_OK)) con.println(CT("Fehler: Geraet nicht mehr verbunden.", "Error: Device no longer connected."));
      else con.println(action == 'k' ? CT("Geraet abgemeldet.", "Device disconnected.") : CT("Geraet gesperrt.", "Device blocked."));
    } else if (action == 'u' && n >= 0 && n < blockCount) {
      uint8_t mac[6];
      memcpy(mac, blockMacs[n], 6);
      setMacBlocked(mac, false);
      con.println(CT("Sperre aufgehoben.", "Block removed."));
    }
    menuClients();
  });
}

// --- Spannungsmessung und Statuszeile -----------------------------------------------

void menuMonitor() {
  con.printf(CT("\n--- Spannungsmessung / Statuszeile ---\n 1 Spannungsmessung an IO%d   [%s]\n 2 Kalibrieren (gemessene Spannung eingeben)\n 3 Statuszeile in der Konsole [%s]\n 0 zurueck\n", "\n--- Voltage monitor / status line ---\n 1 Voltage monitor on IO%d    [%s]\n 2 Calibrate (enter measured voltage)\n 3 Status line in the console [%s]\n 0 back\n"),
             VMON_PIN, onOff(vmonEnabled), diagIntervalMs ? (String(diagIntervalMs / 1000) + " s").c_str() : CT("aus", "off"));
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    if (in == "0") return menuMain();
    if (in == "1") menuRun(vmonEnabled ? "vmon off" : "vmon on");
    else if (in == "2") {
      return menuAsk(CT("Mit dem Multimeter gemessene Spannung in Volt", "Voltage measured with a multimeter, in volts"), menuMonitor, [](const String &volts) {
        menuRun("vmon cal " + volts);
        menuMonitor();
      });
    } else if (in == "3") {
      return menuAsk(CT("Intervall in Sekunden (0 = aus)", "Interval in seconds (0 = off)"), menuMonitor, [](const String &seconds) {
        menuRun("diag " + seconds);
        menuMonitor();
      });
    }
    menuMonitor();
  });
}

// --- Sprache / Language -----------------------------------------------------------------------

void menuLanguage() {
  const uint8_t fixed = preferences.getUChar("lang_def", 0);
  con.printf("\n--- Sprache / Language ---\n Console / Konsole : %s\n Web interface     : %s\n Display           : %s\n", consoleEnglish ? "English" : "Deutsch",
             fixed == 1 ? "Deutsch" : fixed == 2 ? "English" : "automatic / automatisch (browser)", displayEnglish ? "English" : "Deutsch");
  con.println(" 1 Console: English\n 2 Konsole: Deutsch\n 3 Web interface: automatic (browser language)\n 4 Web interface: Deutsch\n 5 Web interface: English\n 0 back / zurueck");
  con.println(" Web 4/5 apply to all browsers until the DE/EN switch is used there. / Gilt fuer alle Browser, bis dort der DE/EN-Schalter benutzt wird.");
  menuKey("> ", [](const String &in) {
    const int n = in.toInt();
    if (in == "0") return menuMain();
    if (n == 1 || n == 2) {
      consoleEnglish = n == 1;
      preferences.putBool("con_en", consoleEnglish);
    } else if (n >= 3 && n <= 5) {
      preferences.putUChar("lang_def", static_cast<uint8_t>(n - 3));
      if (n >= 4) {
        displayEnglish = n == 5;
        preferences.putBool("disp_en", displayEnglish);
      }
    }
    menuLanguage();
  });
}

// --- Hauptmenue ----------------------------------------------------------------------------

void menuMain() {
  con.printf(CT("\n=== %s %s - Menue ===\n", "\n=== %s %s - Menu ===\n"), PRODUCT_NAME, FIRMWARE_VERSION);
  con.println(CT(" 1 Status\n 2 Betriebsart\n 3 WLAN (Router und Bridge)\n 4 Web-Passwort\n 5 Firewall\n 6 Display\n 7 MQTT / Home Assistant\n 8 WLAN-Geraete abmelden/sperren\n 9 Spannungsmessung, Statuszeile\n l Sprache / Language\n t Tasks (CPU, Stack)\n r Neustart\n 0 Menue beenden (Befehle wie 'help' gehen wieder)", " 1 Status\n 2 Mode\n 3 WiFi (router and bridge)\n 4 Web password\n 5 Firewall\n 6 Display\n 7 MQTT / Home Assistant\n 8 Disconnect/block WiFi devices\n 9 Voltage monitor, status line\n l Sprache / Language\n t Tasks (CPU, stack)\n r Restart\n 0 Leave menu (commands like 'help' work again)"));
  menuKey(CT("Auswahl: ", "Choice: "), [](const String &in) {
    if (in == "0") { con.println(CT("Menue beendet.", "Menu closed.")); return; }
    if (in == "1") { printSystemStatus(); return menuMain(); }
    if (in == "2") return menuMode();
    if (in == "3") return menuWifi();
    if (in == "4") return menuWebPass();
    if (in == "5") return menuFirewall();
    if (in == "6") return menuDisplay();
    if (in == "7") return menuMqtt();
    if (in == "8") return menuClients();
    if (in == "9") return menuMonitor();
    if (in == "l") return menuLanguage();
    if (in == "t") { printTasks(); return menuMain(); }
    if (in == "r") {
      return menuKey(CT("Wirklich neu starten? (j/n): ", "Really restart? (y/n): "), [](const String &answer) {
        if (answer == "j" || answer == "J" || answer == "y" || answer == "Y") menuRun("reboot");
        else menuMain();
      });
    }
    menuMain();
  });
}
