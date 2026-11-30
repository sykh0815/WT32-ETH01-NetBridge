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
  con.printf("%s ('-' = abbrechen): ", prompt);
  menuHandler = [back, next](const String &in) {
    if (in == "-") back();
    else next(in);
  };
}

void menuRun(const String &command) {
  menuHandler = nullptr;
  runConsoleCommand(command);
}

const char *onOff(bool value) { return value ? "an" : "aus"; }

// --- Betriebsart ------------------------------------------------------------

void menuMode() {
  con.printf("\n--- Betriebsart: %s ---\n 1 nat\n 2 bridge\n 3 apnat\n 4 apbridge\n 0 zurueck\n", modeKey().c_str());
  menuKey("Auswahl: ", [](const String &in) {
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
  con.println("Suche nach WLANs (dauert einige Sekunden) ...");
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
    con.println("Fehler: Die WLAN-Suche ist fehlgeschlagen.");
  } else if (found == 0) {
    con.println("Keine WLANs gefunden.");
  } else {
    for (int i = 0; i < found && menuScanCount < 20; ++i) {
      const String ssid = WiFi.SSID(i);
      bool duplicate = ssid.isEmpty();  // gleiche SSID mehrfach (Mesh/Repeater): nur den staerksten Eintrag zeigen
      for (int j = 0; j < i && !duplicate; ++j) duplicate = WiFi.SSID(j) == ssid && WiFi.RSSI(j) >= WiFi.RSSI(i);
      if (duplicate) continue;
      menuScanNames[menuScanCount++] = ssid;
      con.printf(" %2d. %-32s %3d%%  Kanal %2d  %s\n", menuScanCount, ssid.c_str(), constrain((WiFi.RSSI(i) + 90) * 100 / 60, 0, 100), WiFi.channel(i),
                 WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "offen" : "gesichert");
    }
  }
  WiFi.scanDelete();
  resumeRouterConnection();
  if (menuScanCount == 0) return menuWifi();
  menuAsk("Nummer des WLANs, das als Router-WLAN gesetzt wird", menuWifi, [](const String &which) {
    const int at = which.toInt() - 1;
    if (at < 0 || at >= menuScanCount) {
      con.println("Fehler: Diese Nummer gibt es nicht.");
      return menuWifi();
    }
    const String name = menuScanNames[at];
    menuAsk("Passwort des WLANs", menuWifi, [name](const String &pass) {
      menuRun("wifi " + name + " " + pass);
      menuWifi();
    });
  });
}

// --- WLAN ---------------------------------------------------------------------

void menuWifi() {
  con.println("\n--- WLAN ---");
  con.printf(" Router-WLAN : %s (%s)\n", routerSsid.isEmpty() ? "nicht eingerichtet" : routerSsid.c_str(), wifiConnected ? "verbunden" : "nicht verbunden");
  con.printf(" WLAN Bridge : \"%s\", %s\n", apSsid.c_str(), setupApPassword.isEmpty() ? (apOpenChosen ? "offen (bewusst)" : "KEIN Passwort") : "Passwort gesetzt");
  con.println(" 1 Router-WLAN setzen\n 2 WLAN der Bridge setzen\n 3 WLAN der Bridge offen lassen\n 4 Nach WLANs suchen und eines als Router-WLAN waehlen\n 0 zurueck");
  menuKey("Auswahl: ", [](const String &in) {
    if (in == "0") return menuMain();
    if (in == "4") return menuScan();
    if (in == "1") {
      menuAsk("Router-WLAN Name", menuWifi, [](const String &name) {
        menuAsk("Router-WLAN Passwort", menuWifi, [name](const String &pass) {
          menuRun("wifi " + name + " " + pass);
          menuWifi();
        });
      });
    } else if (in == "2") {
      menuAsk("Name des Bridge-WLAN", menuWifi, [](const String &name) {
        menuAsk("Passwort (8-63 Zeichen, ohne Leerzeichen)", menuWifi, [name](const String &pass) {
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
  con.printf("\n--- Web-Passwort: %s ---\n 1 Passwort setzen\n 2 Passwortschutz entfernen\n 0 zurueck\n", webPasswordSet() ? "gesetzt" : "KEIN Schutz");
  menuKey("Auswahl: ", [](const String &in) {
    if (in == "0") return menuMain();
    if (in == "2") {
      setWebPassword("");
      con.println("Passwortschutz entfernt.");
      return menuWebPass();
    }
    if (in != "1") return menuWebPass();
    menuAsk("Neues Passwort (8-63 Zeichen)", menuWebPass, [](const String &first) {
      menuAsk("Passwort wiederholen", menuWebPass, [first](const String &second) {
        if (first != second) con.println("Fehler: Die Eingaben stimmen nicht ueberein.");
        else if (!isValidWifiPassword(first)) con.println("Fehler: 8 bis 63 Zeichen, nur ASCII.");
        else {
          setWebPassword(first);
          con.println("Passwort gespeichert (andere Browser muessen sich neu anmelden).");
        }
        menuWebPass();
      });
    });
  });
}

// --- Firewall --------------------------------------------------------------------

void menuFirewall() {
  con.printf("\n--- Firewall: %s ---\n", fwEnabled ? "AKTIV" : "aus");
  con.printf(" 1 Firewall                          [%s]\n", onOff(fwEnabled));
  con.printf(" 2 Standardaktion                    [%s]\n", fwDefaultBlock ? "sperren" : "erlauben");
  con.printf(" 3 Nur Internet, kein Heimnetz       [%s]\n", onOff(fwNoHome));
  con.printf(" 4 Webinterface der Bridge sperren   [%s]\n", onOff(fwNoAdmin));
  con.printf(" 5 WLAN-Geraete voneinander trennen  [%s]\n", onOff(fwIsolate));
  con.printf(" 6 MAC-Filter (nur Liste erlaubt)    [%s]\n", onOff(fwMacFilter));
  con.printf(" Regeln (%d von %d):\n", fwRuleCount, FW_MAX_RULES);
  for (int i = 0; i < fwRuleCount; ++i) {
    const FwRule &r = fwRules[i];
    static const char *const protos[] = {"alle", "tcp", "udp", "icmp"};
    const String ports = fwPortText(r);
    con.printf("   %2d. %s %-6s %-5s %s%s%s  (%lu Treffer)\n", i + 1, r.enabled ? "an " : "aus", r.block ? "sperre" : "erlaub", protos[r.proto & 3],
               fwTargetText(r).c_str(), ports.isEmpty() ? "" : " Port ", ports.c_str(), static_cast<unsigned long>(fwHits[i]));
  }
  con.printf(" MAC-Liste (%d von %d):", fwMacCount, FW_MAX_MACS);
  for (int i = 0; i < fwMacCount; ++i) con.printf(" %s", macToString(fwMacs[i]).c_str());
  con.println();
  con.println(" 7 Regel hinzufuegen   8 Regel loeschen   9 Regel an/aus\n 10 MAC hinzufuegen    11 MAC loeschen    0 zurueck");
  menuKey("Auswahl: ", [](const String &in) {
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
      if (!fwMacFilter && isApMode() && fwMacCount == 0) con.println("Fehler: Der MAC-Filter braucht mindestens eine Adresse (Punkt 10).");
      else {
        fwMacFilter = !fwMacFilter;
        fwSave();
      }
    } else if (n == 7) {
      if (fwRuleCount >= FW_MAX_RULES) {
        con.println("Fehler: Regelliste voll.");
        return menuFirewall();
      }
      menuAsk("Ziel (z. B. 192.168.1.10, 192.168.1.0/24 oder *)", menuFirewall, [](const String &target) {
        FwRule rule{};
        if (!fwParseTarget(target, rule.net, rule.prefix)) {
          con.println("Fehler: Ziel ungueltig.");
          return menuFirewall();
        }
        menuAsk("Protokoll (tcp, udp, icmp oder alle)", menuFirewall, [rule](const String &proto) mutable {
          rule.proto = proto == "tcp" ? FW_TCP : proto == "udp" ? FW_UDP : proto == "icmp" ? FW_ICMP : FW_ANY;
          menuAsk("Port (z. B. 443 oder 1000-2000, * = alle)", menuFirewall, [rule](const String &portText) mutable {
            if (!fwParsePorts(portText == "*" ? String() : portText, rule.portFrom, rule.portTo)) {
              con.println("Fehler: Port ungueltig (1-65535).");
              return menuFirewall();
            }
            if (rule.portFrom != 0 && rule.proto == FW_ICMP) {
              con.println("Fehler: ICMP hat keine Ports.");
              return menuFirewall();
            }
            menuAsk("Aktion (sperren oder erlauben)", menuFirewall, [rule](const String &action) mutable {
              rule.block = !(action == "erlauben" || action == "allow");
              rule.enabled = 1;
              portENTER_CRITICAL(&fwLock);
              fwRules[fwRuleCount] = rule;
              fwHits[fwRuleCount] = 0;
              ++fwRuleCount;
              portEXIT_CRITICAL(&fwLock);
              fwSave();
              con.println("Regel gespeichert (sie gilt sofort).");
              menuFirewall();
            });
          });
        });
      });
      return;
    } else if (n == 8 || n == 9) {
      menuAsk(n == 8 ? "Nummer der Regel, die geloescht wird" : "Nummer der Regel zum Umschalten", menuFirewall, [n](const String &which) {
        const int at = which.toInt() - 1;
        if (at < 0 || at >= fwRuleCount) {
          con.println("Fehler: Diese Regel gibt es nicht.");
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
      menuAsk("MAC-Adresse (aa:bb:cc:dd:ee:ff)", menuFirewall, [](const String &text) {
        uint8_t mac[6];
        if (!fwParseMac(text, mac)) con.println("Fehler: MAC-Adresse ungueltig.");
        else if (fwMacCount >= FW_MAX_MACS) con.println("Fehler: Maximal 16 MAC-Adressen.");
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
      menuAsk("Nummer der MAC-Adresse (1 = erste)", menuFirewall, [](const String &which) {
        const int at = which.toInt() - 1;
        if (at < 0 || at >= fwMacCount) {
          con.println("Fehler: Diese Adresse gibt es nicht.");
        } else if (fwEnabled && fwMacFilter && isApMode() && fwMacCount == 1) {
          con.println("Fehler: Die letzte Adresse bleibt, solange der MAC-Filter aktiv ist.");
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

struct MenuBool { const char *label; bool *value; const char *key; };
struct MenuNum { const char *label; uint8_t *value; uint8_t lo, hi; const char *key; };
const MenuBool menuDispBools[] = {
  {"Display an", &displayOn, "disp_on"},
  {"Nach 1 Minute abdunkeln", &displayDim, "disp_dim"},
  {"Ereignisse kurz einblenden", &displayEvents, "disp_evt"},
  {"WLAN-QR-Code anzeigen", &displayQr, "disp_qr"},
  {"Taster am Gehaeuse", &buttonEnabled, "btn_on"},
  {"Nachtmodus", &nightOn, "night_on"},
};
const MenuNum menuDispNums[] = {
  {"Helligkeit % (10-100)", &displayBrightness, 10, 100, "disp_bri"},
  {"Seite (0 wechseln,1 Web,2 LAN,3 WLAN,4 System,5 Heute,6 QR)", &displayPageMode, 0, 6, "disp_page"},
  {"Sekunden pro Seite (2-60)", &displayInterval, 2, 60, "disp_int"},
  {"Zeitzone (0 Berlin,1 London,2 UTC,3 USA Ost)", &timeZone, 0, static_cast<uint8_t>(TZ_COUNT - 1), "tz"},
  {"Nachtaktion (0 Display aus, 1 abdunkeln)", &nightAction, 0, 1, "night_act"},
};
constexpr int MENU_DISP_BOOLS = sizeof(menuDispBools) / sizeof(menuDispBools[0]);
constexpr int MENU_DISP_NUMS = sizeof(menuDispNums) / sizeof(menuDispNums[0]);

String menuClock(uint16_t minutes) {
  char text[8];
  snprintf(text, sizeof(text), "%02u:%02u", minutes / 60, minutes % 60);
  return text;
}

void menuDisplay() {
  con.println("\n--- Display ---");
  for (int i = 0; i < MENU_DISP_BOOLS; ++i) con.printf(" %2d %-42s [%s]\n", i + 1, menuDispBools[i].label, onOff(*menuDispBools[i].value));
  for (int i = 0; i < MENU_DISP_NUMS; ++i) con.printf(" %2d %-42s [%u]\n", MENU_DISP_BOOLS + i + 1, menuDispNums[i].label, *menuDispNums[i].value);
  const int fromItem = MENU_DISP_BOOLS + MENU_DISP_NUMS + 1;
  con.printf(" %2d Nachtmodus von (HH:MM)                    [%s]\n", fromItem, menuClock(nightFrom).c_str());
  con.printf(" %2d Nachtmodus bis (HH:MM)                    [%s]\n", fromItem + 1, menuClock(nightTo).c_str());
  con.println("  0 zurueck");
  menuKey("Auswahl: ", [fromItem](const String &in) {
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
      snprintf(prompt, sizeof(prompt), "Neuer Wert (%u-%u)", item.lo, item.hi);
      return menuAsk(prompt, menuDisplay, [at](const String &text) {
        const MenuNum &item = menuDispNums[at];
        const long value = text.toInt();
        if (value < item.lo || value > item.hi) {
          con.println("Fehler: Wert ausserhalb des Bereichs.");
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
      return menuAsk(isFrom ? "Nachtmodus von (HH:MM)" : "Nachtmodus bis (HH:MM)", menuDisplay, [isFrom](const String &text) {
        const int colon = text.indexOf(':');
        const long hours = colon < 1 ? -1 : text.substring(0, colon).toInt();
        const long minutes = colon < 1 ? -1 : text.substring(colon + 1).toInt();
        if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
          con.println("Fehler: Uhrzeit als HH:MM eingeben, z. B. 22:30.");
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
  con.printf("\n--- MQTT / Home Assistant ---\n 1 MQTT                [%s]\n 2 Server              [%s]\n 3 Port                [%u]\n 4 Benutzer            [%s]\n 5 Passwort            [%s]\n 6 Themen-Praefix      [%s]\n 0 zurueck\n",
             onOff(mqttEnabled), mqttHost.isEmpty() ? "-" : mqttHost.c_str(), mqttPort, mqttUser.isEmpty() ? "-" : mqttUser.c_str(), mqttPass.isEmpty() ? "-" : "gesetzt", mqttPrefix.c_str());
  menuKey("Auswahl: ", [](const String &in) {
    const int n = in.toInt();
    if (in == "0") return menuMain();
    if (n == 1) {
      mqttEnabled = !mqttEnabled;
      preferences.putBool("mq_on", mqttEnabled);
      menuMqttApply();
    } else if (n >= 2 && n <= 6) {
      static const char *const prompts[] = {"Server (Name oder IP)", "Port (1-65535)", "Benutzer", "Passwort", "Themen-Praefix"};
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
    con.println("Geraete abmelden/sperren geht nur in den Access-Point-Betriebsarten.");
    return menuMain();
  }
  static uint8_t macs[ESP_WIFI_MAX_CONN_NUM][6];
  static int count;
  wifi_sta_list_t list{};
  count = 0;
  if (esp_wifi_ap_get_sta_list(&list) == ESP_OK) {
    for (int i = 0; i < list.num && i < ESP_WIFI_MAX_CONN_NUM; ++i) memcpy(macs[count++], list.sta[i].mac, 6);
  }
  con.printf("\n--- WLAN-Geraete: %d verbunden ---\n", count);
  for (int i = 0; i < count; ++i) con.printf(" %d. %s\n", i + 1, macToString(macs[i]).c_str());
  con.printf(" Gesperrt (%d):\n", blockCount);
  for (int i = 0; i < blockCount; ++i) con.printf(" %d. %s\n", i + 1, macToString(blockMacs[i]).c_str());
  con.println(" k <Nr> abmelden   b <Nr> sperren   u <Nr> Sperre aufheben   0 zurueck");
  menuKey("Auswahl: ", [](const String &in) {
    if (in == "0") return menuMain();
    const int n = in.substring(1).toInt() - 1;
    const char action = in.isEmpty() ? 0 : in[0];
    uint16_t aid = 0;
    if ((action == 'k' || action == 'b') && n >= 0 && n < count) {
      if (action == 'b' && !setMacBlocked(macs[n], true)) con.println("Fehler: Sperrliste voll.");
      else if (action == 'k' && (esp_wifi_ap_get_sta_aid(macs[n], &aid) != ESP_OK || esp_wifi_deauth_sta(aid) != ESP_OK)) con.println("Fehler: Geraet nicht mehr verbunden.");
      else con.println(action == 'k' ? "Geraet abgemeldet." : "Geraet gesperrt.");
    } else if (action == 'u' && n >= 0 && n < blockCount) {
      uint8_t mac[6];
      memcpy(mac, blockMacs[n], 6);
      setMacBlocked(mac, false);
      con.println("Sperre aufgehoben.");
    }
    menuClients();
  });
}

// --- Spannungsmessung und Statuszeile -----------------------------------------------

void menuMonitor() {
  con.printf("\n--- Spannungsmessung / Statuszeile ---\n 1 Spannungsmessung an IO%d   [%s]\n 2 Kalibrieren (gemessene Spannung eingeben)\n 3 Statuszeile in der Konsole [%s]\n 0 zurueck\n",
             VMON_PIN, onOff(vmonEnabled), diagIntervalMs ? (String(diagIntervalMs / 1000) + " s").c_str() : "aus");
  menuKey("Auswahl: ", [](const String &in) {
    if (in == "0") return menuMain();
    if (in == "1") menuRun(vmonEnabled ? "vmon off" : "vmon on");
    else if (in == "2") {
      return menuAsk("Mit dem Multimeter gemessene Spannung in Volt", menuMonitor, [](const String &volts) {
        menuRun("vmon cal " + volts);
        menuMonitor();
      });
    } else if (in == "3") {
      return menuAsk("Intervall in Sekunden (0 = aus)", menuMonitor, [](const String &seconds) {
        menuRun("diag " + seconds);
        menuMonitor();
      });
    }
    menuMonitor();
  });
}

// --- Sprache ------------------------------------------------------------------------------

void menuLanguage() {
  const uint8_t fixed = preferences.getUChar("lang_def", 0);
  con.printf("\n--- Sprache / Language ---\n Standard fuer Webinterface: %s\n Display: %s\n", fixed == 1 ? "Deutsch" : fixed == 2 ? "English" : "automatisch (Browser)", displayEnglish ? "English" : "Deutsch");
  con.println(" 1 automatisch (Sprache des Browsers)\n 2 Deutsch\n 3 English\n 0 zurueck");
  con.println(" Die feste Sprache (2/3) gilt fuer alle Browser, bis dort der DE/EN-Schalter benutzt wird.");
  menuKey("Auswahl: ", [](const String &in) {
    const int n = in.toInt();
    if (in == "0") return menuMain();
    if (n >= 1 && n <= 3) {
      preferences.putUChar("lang_def", static_cast<uint8_t>(n - 1));
      if (n >= 2) {
        displayEnglish = n == 3;
        preferences.putBool("disp_en", displayEnglish);
      }
    }
    menuLanguage();
  });
}

// --- Hauptmenue ----------------------------------------------------------------------------

void menuMain() {
  con.printf("\n=== %s %s - Menue ===\n", PRODUCT_NAME, FIRMWARE_VERSION);
  con.println(" 1 Status\n 2 Betriebsart\n 3 WLAN (Router und Bridge)\n 4 Web-Passwort\n 5 Firewall\n 6 Display\n 7 MQTT / Home Assistant\n 8 WLAN-Geraete abmelden/sperren\n 9 Spannungsmessung, Statuszeile\n l Sprache / Language\n t Tasks (CPU, Stack)\n r Neustart\n 0 Menue beenden (Befehle wie 'help' gehen wieder)");
  menuKey("Auswahl: ", [](const String &in) {
    if (in == "0") { con.println("Menue beendet."); return; }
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
      return menuKey("Wirklich neu starten? (j/n): ", [](const String &answer) {
        if (answer == "j" || answer == "J") menuRun("reboot");
        else menuMain();
      });
    }
    menuMain();
  });
}
