# Änderungsprotokoll

🇬🇧 [English](CHANGELOG.md) | 🇩🇪 **Deutsch**

Alle wichtigen Änderungen an diesem Projekt stehen in dieser Datei.

Die Versionsnummern folgen dem Schema **MAJOR.MINOR.PATCH**:

- **MAJOR**: inkompatible Änderungen (z. B. Einstellungen müssen neu eingegeben werden)
- **MINOR**: neue Funktionen
- **PATCH**: nur Fehlerbehebungen (geschrieben z. B. als `2.2.1`; fehlt die dritte Stelle, ist `.0`
  gemeint)

Die aktuelle Version steht in `src/main.cpp` (`FIRMWARE_VERSION`) und wird im Webinterface und in
der seriellen Ausgabe angezeigt.

## [3.35.3] – 01.12.2026

- **Fix:** Das Webinterface wurde zeitweise ohne Formatierung angezeigt (defekte Ansicht). Der Seitenkopf (ca. 35 KB CSS) wird jetzt in Teilen gesendet statt als ein großer String aufgebaut zu werden, was bei fragmentiertem Heap fehlschlug.

## [3.35.2] – 01.12.2026

- **Fix:** Die letzte Befehlskarte einer Gruppe füllt jetzt die ganze Zeile (kein leeres Feld daneben).

## [3.35.1] – 01.12.2026

- **Fix:** Die Befehlsliste in der Web-Konsole zeigt keinen grauen Leerblock mehr neben dem letzten Befehl einer Gruppe.

## [3.35.0] – 30.11.2026

- **Webinterface: Befehlsliste in der Konsole.** Der Bereich „Konsole“ zeigt alle Befehle übersichtlich in Gruppen
  (Information, Menü und Sprache, Netzwerk, System) mit Kurzbeschreibung. Ein Klick trägt den Befehl in die Eingabe ein,
  bei Befehlen ohne Parameter (mit ▶) wird er sofort ausgeführt.
- **Konsolensprache vollständig.** Auch die Protokollzeilen (Ethernet, WLAN, Firewall, Notfall-Reset, Home Assistant,
  Diag-Zeile …) folgen jetzt `lang de|en` (Standard: Englisch). Die Befehlszeile am Ende von `status` nennt `menu` und `lang`.

## [3.34.2] – 30.11.2026

- **Konsole: letzte deutsche Reste übersetzt.** Grund des letzten Starts, „Kerne“ in der Chip-Zeile, Meldungen des CPU-Balkens und die Fehlermeldungen von `ap` (Name/Passwort) folgen jetzt der Konsolensprache.

## [3.34.1] – 30.11.2026

- **Konsole: Übersetzung vervollständigt.** Hauptmenü, Befehlsübersicht und weitere Texte mit Apostroph waren in der gewählten Sprache nicht übersetzt (gemischt Deutsch/Englisch); jetzt folgen sie `lang de|en`.

## [3.34.0] – 30.11.2026

- **Konsolensprache.** Die serielle Konsole, die Web-Konsole und das Menü gibt es jetzt auf Englisch und Deutsch,
  **unabhängig vom Webinterface**. **Standard: Englisch.** Umschalten mit `lang de` / `lang en` oder im Menü unter
  „Sprache / Language“ (dort auch Webinterface-Sprache und Display-Sprache).

## [3.33.1] – 30.11.2026

- **Menü: Sprache.** Die im Menü gewählte Sprache wirkt jetzt auch, wenn der Browser schon per DE/EN-Schalter eine Sprache (Cookie) gespeichert hat; der Schalter im Webinterface hebt die feste Sprache wieder auf.

## [3.33.0] – 30.11.2026

- **Menü: WLAN-Scan.** Unter „WLAN“ sucht Punkt 4 nach Netzen (Stärke, Kanal, offen/gesichert) und setzt das gewählte
  als Router-WLAN.
- **Menü: Sprachumschaltung.** Neue Seite „Sprache / Language“: Standardsprache des Webinterfaces (automatisch nach
  Browser, Deutsch, English) und Sprache des Displays. Die Wahl über den DE/EN-Schalter im Browser hat weiter Vorrang.

## [3.32.0] – 30.11.2026

- **Textmenü in der Konsole.** `menu` (oder `m`) öffnet ein Menü mit nummerierten Seiten – in der seriellen Konsole und in
  der Web-Konsole. Es bildet die Einstellungen des Webinterfaces ab: Status, Betriebsart, Router- und Bridge-WLAN,
  Web-Passwort, Firewall (Schalter, Regeln, MAC-Liste), Display (Schalter, Helligkeit, Seite, Zeitzone, Nachtmodus),
  MQTT/Home Assistant, WLAN-Geräte abmelden/sperren, Spannungsmessung, Statuszeile, Tasks und Neustart.
  Eingaben werden mit `-` abgebrochen, `0` geht eine Ebene zurück. Passwörter erscheinen nicht im Befehlsecho.
- Intern: Sperren/Entsperren von WLAN-Geräten in einer gemeinsamen Funktion (Webinterface und Menü).
- Noch nicht im Menü: WLAN-Scan, Sprache.

## [3.31.2] – 27.11.2026

### Geändert
- **Diag-Zeile zeigt verworfene Frames** (gesamt und wegen voller Warteschlange). Beim ESP32-S3-ETH läuft der SPI-Takt des W5500
  jetzt mit 40 MHz. Messung auf dem S3-Board: etwa 7 Mbit/s bei 50–80 % Last auf beiden Kernen; die Warteschlange läuft nicht
  über, der W5500-Treiber (CPU je Paket) ist die Grenze.

## [3.31.1] – 27.11.2026

### Behoben
- **Konsole: Pin der Spannungsmessung.** Die Konsolentexte zeigen jetzt den tatsächlich verwendeten Pin (IO39 beim WT32-ETH01, IO3 beim ESP32-S3-ETH).
- **ESP32-S3-ETH getestet.** Erster Test auf dem Board: W5500-Verbindung (100 Mbit/s), WLAN-Access-Point und Webinterface laufen.

## [3.31.0] – 27.11.2026

### Hinzugefügt
- **Zweites Board: Waveshare ESP32-S3-ETH (experimentell).** Neue PlatformIO-Umgebung `esp32-s3-eth` (W5500 über SPI statt
  LAN8720; Pins für Display, Taster und Spannungsmessung angepasst; serielle Konsole über USB). Der Build für den WT32-ETH01
  bleibt unverändert. Das Board wählst du beim Bauen (`pio run -e wt32-eth01` / `-e esp32-s3-eth`). Hardwaretests auf dem S3-Board stehen noch aus.
- **Releases für beide Boards.** `tools/release.sh` baut jetzt beide Boards und hängt die Dateien je Board an
  (`wt32-eth01-…` und `esp32-s3-eth-…`). Die README hat eine Tabelle „Unterstützte Boards“.

## [3.30.0] – 26.11.2026

### Hinzugefügt
- **Web-Konsole.** Neuer Bereich „Konsole“ im Webinterface: dieselben Befehle wie in der seriellen Konsole (`help`, `status`,
  `mode`, `ap`, `wifi`, `tasks`, `reboot` …), mit Ausgabe und Befehlsverlauf (Pfeiltasten). Geschützt durch die Web-Anmeldung.

### Geändert
- **Betriebsart-Auswahl: Router-WLAN direkt bei NAT bzw. Bridge.** Wer „NAT“ oder „Bridge“ wählt, sieht jetzt direkt im
  Formular das Router-WLAN (WLAN-Suche, Name, Passwort), das zusammen mit der Betriebsart gespeichert wird. Der WLAN-Name ist Pflicht.

## [3.29.2] – 26.11.2026

### Geändert
- **Webinterface: heller Statuskopf.** Der Kopf ist jetzt hell (Akzentstreifen in der Farbe der Betriebsart), damit das Bild des
  Controllers gut erkennbar ist. Im Dunkelmodus liegt das Bild auf einer hellen Platte.

## [3.29.1] – 26.11.2026

### Geändert
- **Webinterface: eckige Formen und ruhigeres Farbkonzept.** Alle Kästen, Schaltflächen, Marken und Schalter haben spitze Ecken
  (nur Status-Punkte bleiben rund). Der Statuskopf ist jetzt wie die Seitenleiste dunkel; die Betriebsart zeigt eine Akzentfarbe.

## [3.29.0] – 26.11.2026

### Neu
- **Serielle Konsole: WLAN über die Konsole einstellen.** `ap <Name> <Passwort>` / `ap open` setzt das eigene WLAN der Bridge
  (nötig für die Access-Point-Betriebsarten), `wifi <Name> <Passwort>` setzt das Router-WLAN und verbindet. Ohne Angaben
  zeigen beide den aktuellen Stand. Ein Passwort muss damit nicht mehr zuerst im Webinterface gesetzt werden.
- **Serielle Konsole: Befehl `help`** und eine **Startseite direkt nach dem Hochfahren** (Version, Betriebsart, WLAN, Webinterface, alle Befehle).
- **Die Konsole zeigt die getippten Zeichen an** (Echo, Rücktaste funktioniert).

### Geändert
- Die ständige Statuszeile `Diag:` ist standardmäßig aus (`diag on` schaltet sie wieder ein).

## [3.28.0] – 26.11.2026

### Neu
- **Serielle Konsole: Befehl `mode`.** `mode` zeigt die Betriebsart; `mode nat|bridge|apnat|apbridge` speichert eine neue
  und startet das Gerät neu. Die Access-Point-Betriebsarten brauchen ein zuvor im Webinterface festgelegtes WLAN-Passwort.

## [3.27.0] – 25.11.2026

### Neu
- **Neues Design des Webinterfaces.** Am PC gruppiert eine Seitenleiste die Bereiche (Verbindung, Schutz, Gerät) mit
  einer Status-LED je Eintrag; am Handy ersetzt sie eine Tab-Leiste unten (seltene Bereiche unter „Mehr“). Ein Klick
  auf einen Eintrag zeigt nur diesen Bereich; „Status“ zeigt Board, Betriebsart und die Live-Kacheln. Die Seite folgt
  automatisch der hellen oder dunklen Einstellung des Geräts. Der Kopf ist nach Betriebsart eingefärbt.

## [3.26.5] – 06.11.2026

### Behoben
- **Entsperren des letzten gesperrten WLAN-Geräts wird jetzt gespeichert.** Der letzte Eintrag der Sperrliste wurde
  nur im RAM entfernt; nach einem Neustart war das Gerät wieder gesperrt.

## [3.26.4] – 06.11.2026

### Behoben
- **AP-Bridge: Senden über Ethernet wird jetzt serialisiert.** Der WLAN-Task (WLAN → LAN) und der TCP/IP-Task
  (Webinterface, MQTT) konnten gleichzeitig über Ethernet senden, was der Treiber nicht unterstützt; bei hoher
  Last (z. B. Speedtest mit mehreren WLAN-Geräten) führte das vermutlich zum dauerhaften Sendeausfall.

## [3.26.3] – 06.11.2026

### Behoben
- **AP-Bridge: Ausfall des Ethernet-Sendewegs erholt sich jetzt.** Die Log-Analyse zeigte, dass das Senden nach
  hoher Last mit Fehler 0x101 ausfiel; ein Neustart nur des Ethernet-Treibers half nicht (endlose
  Neustart-Schleife, Webinterface und WLAN nicht erreichbar). Fällt das Senden binnen 30 s nach einem
  Ethernet-Neustart erneut aus, startet jetzt der gesamte ESP neu.

## [3.26.2] – 05.11.2026

### Geändert
- **AP-Bridge: Ethernet-Sendeüberwachung.** Nach langer Laufzeit konnte der Ethernet-Sendeweg ausfallen (Webinterface
  nicht erreichbar, WLAN-Geräte bekommen keine Adresse, Empfang lief weiter). Sendefehler werden jetzt
  gezählt und in der Diag-Zeile angezeigt („LAN-Sendefehler“); nach 30 Fehlern in Folge startet das Ethernet
  automatisch neu (wie bisher bei fehlendem Empfang).

## [3.26.1] – 04.11.2026

### Geändert
- **Webinterface:** Das MQTT-Zeichen steht jetzt oben rechts unter der Sprachauswahl statt im Menü.

## [3.26.0] – 04.11.2026

### Geändert
- **Webinterface, Optik:** Jeder Menüpunkt oben hat ein Piktogramm. Neue, passendere Piktogramme für Uplink
  (LAN-Port), WLAN-Geräte, Heimnetz, Betriebsart und Einrichtungs-WLAN. Der Abschnitt heißt jetzt
  „Home Assistant / MQTT“ und hat ein Home-Assistant-Piktogramm. Ist MQTT aktiv, steht links im Menü ein
  kleines MQTT-Zeichen (grün = verbunden, gelb = nicht verbunden).

## [3.25.0] – 04.11.2026

### Neu
- **Webinterface: WLAN-Geräte sperren.** In der Liste „WLAN-Geräte“ hat jedes Gerät eine Taste „Sperren“;
  gesperrte Geräte stehen darunter mit „Entsperren“ (gleiche Sperrliste wie in Home Assistant).

## [3.24.0] – 04.11.2026

### Neu
- **WLAN-Geräte sperren:** `POST /api/block?mac=…&on=1|0`. Gesperrte Geräte werden nach jedem Verbindungsversuch
  sofort wieder abgemeldet (bis zu 16, dauerhaft gespeichert, Access-Point-Modi). In der HACS-Integration als
  Schalter „Sperren“ je Gerät; `/api/state` enthält die Liste `blocked`.

## [3.23.1] – 04.11.2026

### Geändert
- **Home Assistant (MQTT): Diagnose im Log.** Bei fehlgeschlagener Verbindung steht jetzt der Grund da
  (Broker nicht erreichbar, keine Antwort, Benutzer/Passwort abgelehnt).

## [3.23.0] – 04.11.2026

### Neu
- **WLAN-Geräte abmelden:** `POST /api/kick?mac=…` trennt ein verbundenes WLAN-Gerät (Access-Point-Modi). Die
  HACS-Integration zeigt dafür jedes Gerät einzeln mit einer Taste „Abmelden“.

## [3.22.1] – 04.11.2026

### Behoben
- **MQTT/Home Assistant: Verbindung brach alle 45 s ab.** Der Keep-Alive-Ping wurde nie gesendet, solange
  Status-Meldungen liefen; jetzt wird regelmäßig gepingt.

## [3.22.0] – 04.11.2026

### Neu
- **Schnittstelle für die HACS-Integration** (ohne MQTT-Broker): `GET /api/state`, `POST /api/display?on=0|1`,
  `POST /api/restart`; Zugriff mit Zugangs-Token (steht im Abschnitt „Home Assistant“) oder Webinterface-Sitzung.
- **mDNS-Dienst `_netbridge._tcp`:** Home Assistant findet das Gerät selbst (sobald es eine IP im Heimnetz hat).

## [3.21.1] – 04.11.2026

### Neu
- **Home Assistant: verbundene WLAN-Geräte.** Der Sensor „WiFi devices“ trägt die Liste der Geräte (MAC, IP,
  Name, Hersteller, Signal, Verbindungsdauer) als Attribut `devices` (Access-Point-Modi).

## [3.21.0] – 04.11.2026

### Neu
- **Home-Assistant-Anbindung per MQTT** (neuer Abschnitt „Home Assistant“ im Webinterface, standardmäßig aus):
  Broker, Port, Benutzer, Passwort und Topic-Präfix eintragen – das Gerät meldet sich per MQTT-Discovery
  automatisch in Home Assistant an. Entitäten: Uplink, Download-/Upload-Rate, freier Heap, CPU-Last,
  Laufzeit, Betriebsart, WLAN-Geräte und Kanal (Access-Point-Modi) bzw. WLAN-Signal (NAT), verworfene Frames
  und LAN-Neustarts (AP-Bridge), Versorgungsspannung (falls aktiv); Schalter „Display“ und Taste „Neustart“.
  Last Will meldet das Gerät als „nicht verfügbar“. Eigener kleiner MQTT-Client, keine externe Bibliothek.

## [3.20.2] – 04.11.2026

### Behoben
- **Harmlose Fehlermeldungen im seriellen Log nach dem Werksreset** („nvs_get_str len fail: ssid NOT_FOUND“
  u. a.): Einstellungen, die noch nicht gespeichert sind, werden jetzt vor dem Lesen geprüft.

## [3.20.1] – 04.11.2026

### Entfernt
- Die Abschaltung von 802.11b (3.20.0) wirkte nicht: Der ESP32 erlaubt für den Access Point nur b, b/g oder
  b/g/n, „nur g/n“ liefert Fehler 258 und blieb ohne Wirkung. Der Aufruf ist entfernt. Die in 3.20.0
  gemessene Verbesserung stammt von der anderen Kanalwahl (Kanal 6 statt 11), nicht von dieser Änderung.

## [3.20.0] – 04.11.2026

### Geändert
- **Access Point-Betriebsarten: kein 802.11b mehr** (nur g/n). Beacons und Broadcasts werden dadurch mit
  6 statt 1 Mbit/s gesendet und belegen die Funkstrecke kürzer; das schafft etwas mehr Durchsatz.
  Geräte, die ausschließlich 802.11b können, verbinden sich nicht mehr.

## [3.19.1] – 04.11.2026

### Geändert
- **Diagnose für das Captive Portal:** Die serielle Ausgabe zeigt jetzt, wann sich ein WLAN-Gerät mit welcher MAC
  verbindet und trennt (mit Trennungsgrund), und bei jeder Captive-Portal-Umleitung die IP des Geräts.

## [3.19.0] – 04.11.2026

### Geändert
- **Weniger RAM beim Aufruf des Webinterface:** Das Skript der Hauptseite (rund 16 KB) liegt jetzt als Literal
  im Flash und wird beim Senden direkt ausgegeben, statt im RAM zusammengesetzt zu werden. Die Abschnitte
  „Betriebsart“, „WLAN“ und „Router-WLAN“ entstehen erst beim Senden. Die Speicherspitze beim Seitenaufruf
  sinkt dadurch deutlich; es bleiben größere zusammenhängende Blöcke frei (stabiler unter Last, z. B. mit
  Speedtest bei geöffnetem Webinterface).

## [3.18.2] – 04.11.2026

### Behoben
- **Captive Portal auf dem iPhone:** Der Verbindungstest von iOS/macOS bekommt jetzt sofort eine kleine Seite mit
  der Schaltfläche „Webinterface öffnen“ statt einer Weiterleitung auf die große Einrichtungsseite (über 50 KB).
  Das Anmeldefenster erscheint dadurch auch bei schwacher Funkverbindung; die große Seite lädt erst nach dem Tippen.

## [3.18.1] – 04.11.2026

### Behoben
- **Einrichtungsseite im Einrichtungs-WLAN nicht erreichbar / Captive Portal ohne Anmeldefenster.** Das
  Einrichtungs-WLAN saß immer auf Kanal 1; dort stört die Umgebung so stark, dass die Verbindung zum Handy
  abbrach, bevor die Seite geladen war („Connection reset by peer“). Ohne eingetragenes Router-WLAN wählt die
  Bridge jetzt beim Start den ruhigsten Kanal (1, 6 oder 11) und sendet mit 20 MHz Kanalbreite.

## [3.18.0] – 04.11.2026

### Neu
- **Display im Einrichtungsmodus** (kein Router-WLAN eingetragen) zeigt im Wechsel: QR-Code zum Verbinden mit
  dem Einrichtungs-WLAN, **zweiten QR-Code mit der Adresse der Einrichtungsseite** (`http://192.168.4.1`),
  die Adresse als Text sowie **Firmware-Version und MAC-Adresse**.
- **Nach dem Werksreset** zeigt das Display zuerst „Werksreset“ mit Rückwärtszähler (10 s), dann den Einrichtungsmodus.

### Behoben
- **Captive Portal öffnete sich auf dem iPhone nicht.** Die Bridge bot per DHCP nicht sicher sich selbst als
  DNS-Server an; die Umleitung erreichte das Handy dann nie. Der DNS-Server wird jetzt ausdrücklich angeboten.
  Jede Umleitung steht zur Fehlersuche in der seriellen Ausgabe („Captive Portal: …“).

## [3.17.2] – 04.11.2026

### Behoben
- **Display nach dem Notfall-Reset dunkel:** Der Werksreset hatte auch den Displaytyp gelöscht. Hardware-
  Einstellungen (Displaytyp, Ausrichtung, TFT-Anpassungen, Spannungsmessung) bleiben jetzt erhalten.

### Neu
- **Einrichtungsmodus am Display:** Solange kein Router-WLAN eingetragen ist (frische Bridge oder nach dem
  Werksreset), zeigt das Display abwechselnd den **QR-Code zum Verbinden** mit dem Einrichtungs-WLAN und die
  **Adresse der Einrichtungsseite**.

## [3.17.1] – 04.11.2026

### Geändert
- **Webinterface:** Logo mit Produktname und Version stehen jetzt über der Menüleiste.

## [3.17.0] – 04.11.2026

### Geändert
- **Notfall-Reset (3× Strom aus/an) setzt jetzt alles auf Werkseinstellung zurück:** Betriebsart (NAT),
  gespeichertes Router-WLAN, Firewall, Display, Passwörter und Namen werden gelöscht; die Bridge startet im
  Einrichtungs-WLAN. Vorher wurden nur die Betriebsart und das Webinterface-Passwort zurückgesetzt, das
  Router-WLAN blieb eingetragen.

## [3.16.0] – 04.11.2026

### Neu
- **Access Point: Kanalwahl beim Start.** Die Bridge scannt beim Start die 2,4-GHz-Umgebung und nimmt den
  ruhigsten der Kanäle 1, 6 und 11 (vorher immer Kanal 1). Das Ergebnis steht in der seriellen Ausgabe
  („AP-Kanal: …“) und als `apChannel` in den Statusdaten. Der Start dauert dadurch einige Sekunden länger.

### Geändert
- Access Point (Bridge): Frames an WLAN-Geräte werden höchstens 20 ms (vorher 100 ms) wiederholt. Das hält
  die Latenz niedrig, wenn der WLAN-Treiber einmal keinen Sendepuffer frei hat.

## [3.15.3] – 04.11.2026

### Geändert
- **Access Point-Betriebsarten: WLAN-Kanalbreite fest 20 MHz** (vorher 40 MHz möglich). 40 MHz ist auf dem
  überfüllten 2,4-GHz-Band störanfälliger und kann Übertragungswiederholungen und Verluste verursachen.

## [3.15.2] – 04.11.2026

### Behoben
- **Access Point (Bridge): Daten an das iPhone kamen kaum durch** (Ping 0,5–1,5 s, über die Hälfte der
  Frames verworfen). Broadcast/Multicast-Frames bleiben im WLAN-Treiber gepuffert, solange Geräte im
  Energiesparmodus sind, und belegen die wenigen Sendepuffer. Jetzt gelangen nur noch notwendige
  Rundsendungen ins WLAN (ARP, DHCP, IPv6-Nachbarsuche; höchstens 15/s) und Geräte-Suche (mDNS, SSDP;
  höchstens 3/s). Alles andere wird verworfen (Zähler `groupsFiltered` in den Statusdaten).

### Geändert
- **Menüleiste** neu gestaltet: Schaltflächen als Kapseln, die jede Zeile gleichmäßig füllen, weißer Hintergrund.

## [3.15.1] – 04.11.2026

### Geändert
- **Menüleiste:** gleich breite, ausgerichtete Schaltflächen im Raster; die aktive Kategorie ist hervorgehoben.
- **Menü als Ziehharmonika:** Ein Klick öffnet die Kategorie und schließt alle anderen; ein erneuter Klick
  auf die offene Kategorie schließt sie wieder.

## [3.15.0] – 04.11.2026

### Neu
- **Webinterface umgebaut:** Oben steht eine Menüleiste mit allen Kategorien (Sprung per Klick, der Bereich
  klappt dabei auf). Alle Kategorien sind beim Laden eingeklappt – auch „Uplink“, „WLAN-Geräte“ und die
  Liste „Geräte im Heimnetz“, die vorher dauerhaft geladen wurde.
- **Live-Daten nur auf Anfrage:** Die Statusdaten (Datenrate, WLAN-Geräte) werden nur noch abgefragt,
  solange einer dieser Bereiche offen ist; die Geräteliste wird nur bei geöffnetem Bereich übertragen
  (`/status?nb=1`). Das entlastet die Bridge im Betrieb.

### Behoben
- Die Firmware-Version in der Statusseite stand noch auf 3.14.5 (Versionsnummer 3.14.6 fehlte im Code).

## [3.14.6] – 04.11.2026

### Behoben
- **Access Point (Bridge): Webinterface bremste den Durchsatz.** Die Statusseite fragte alle 2 s die
  Statusdaten ab; der Webserver läuft auf demselben Kern wie die Weiterleitung. In dieser Betriebsart
  wird jetzt nur noch alle 6 s abgefragt, und gar nicht, solange der Browser-Tab im Hintergrund ist.

## [3.14.5] – 03.11.2026

### Behoben
- **Access Point (Bridge): Ethernet hing nach einem Speedtest.** Unter Volllast war der freie Speicher
  auf ~44 KB gefallen; danach empfing Ethernet nichts mehr (Bridge und WLAN-Geräte im Heimnetz nicht
  mehr erreichbar). Die Warteschlange ist jetzt kleiner (24 Frames), und unter 60 KB freiem Speicher
  werden keine Frames mehr gepuffert. Zusätzlich startet ein Wächter Ethernet neu, wenn 15 s lang nichts
  empfangen wurde (serielle Meldung, Zähler `lanRestarts` in den Statusdaten).

## [3.14.4] – 03.11.2026

### Behoben
- **Access Point (Bridge): Durchsatz.** Broadcast/Multicast aus dem Heimnetz (mDNS, SSDP, IPv6 …) laufen
  im WLAN mit der niedrigsten Datenrate und haben die Sendepuffer des WLAN-Treibers gefüllt, sodass
  für die Nutzdaten kein Platz blieb (Fehler `ESP_ERR_NO_MEM`). Sie gehen jetzt mit höchstens 50 Frames
  pro Sekunde ins WLAN und werden bei vollem Puffer nicht erneut gesendet. Neuer Zähler
  `groupsLimited` in den Statusdaten.

## [3.14.3] – 03.11.2026

### Behoben
- **Access Point (Bridge): Durchsatz.** Ist der WLAN-Sendepuffer voll, wird jetzt jede Millisekunde erneut
  gesendet statt mit immer längeren Pausen (bisher 2, 4, 6 … ms). Die Warteschlange läuft dadurch
  seltener über.
- Statusdaten: getrennte Zähler für verworfene Frames (Warteschlange voll / vom WLAN-Treiber
  abgelehnt) und der letzte Fehlercode des Treibers, zur Fehlersuche.

## [3.14.2] – 03.11.2026

### Behoben
- **Access Point (Bridge): fast kein Durchsatz.** Ethernet läuft in dieser Betriebsart im
  Promiscuous-Modus und hat auch Frames für fremde Geräte im Heimnetz ins WLAN weitergereicht. Lehnte
  der WLAN-Treiber einen solchen Frame ab, wurde er bis zu ~2,5 s lang erneut gesendet, und die ganze
  Weiterleitung stand still. Jetzt gehen nur Broadcast/Multicast und Frames an verbundene WLAN-Geräte
  ins WLAN. Erneut gesendet wird nur bei vollem Sendepuffer. Broadcast/Multicast wird bei voller
  Warteschlange verworfen, damit die Nutzdaten Vorrang haben.
- Webinterface: Die Frame-Zähler (LAN → WLAN, WLAN → LAN, verworfen) werden auch im Modus „Access
  Point (Bridge)“ angezeigt.

## [3.14.1] – 03.11.2026

### Behoben
- **TFT: Hintergrundbeleuchtung** geht jetzt mit dem Display aus (Einstellung, Taster, Nachtmodus „aus“),
  wenn sie an IO17 angeschlossen ist. Bisher wurde nur die Anzeige abgeschaltet, die Beleuchtung blieb an;
  auch Helligkeitsregler und Abdunkeln schalten sie bei ausgeschaltetem Display nicht mehr ein.
- **Notfall-Reset** (3-mal Strom aus/an) funktionierte oft nicht: Bei kurzem Trennen fällt die Spannung
  nur unter die Brownout-Schwelle, der ESP32 meldet dann „Brownout“ statt „Stromversorgung eingeschaltet“
  und der Zähler wurde zurückgesetzt. Beides zählt jetzt. Die serielle Ausgabe zeigt beim Start
  „Notfall-Reset: Start N von 3“.

## [3.14] – 19.10.2026

### Neu
- Display-Seite **WLAN-QR-Code** (wahlweise im Wechsel oder fest): Handys verbinden sich per Scan mit
  dem WLAN der Bridge (Access-Point-Modi: eigenes WLAN, Client-Modi: Setup-WLAN). Eigener kleiner
  QR-Generator (Byte-Modus, Version 1–6, portiert nach der Bibliothek von Project Nayuki, MIT), gegen die
  Referenz-Implementierung und einen QR-Leser geprüft.
- Display-Seite **Heute**: Datenmenge Download/Upload, Spitzenwerte und maximale Zahl der WLAN-Geräte
  seit Mitternacht (bzw. seit dem Start, bis die Uhrzeit bekannt ist).
- **Uhrzeit** per Internet (NTP) mit wählbarer Zeitzone, angezeigt in der Kopfzeile des Displays.
- **Nachtmodus** (abschaltbar): Display zwischen zwei Uhrzeiten aus oder dunkel.
- **Optionaler Taster an IO36** (gegen GND, 10 kΩ Pull-up nach 3V3): kurz drücken zeigt 30 s lang die
  nächste Seite und hebt den Nachtmodus kurz auf, lang (1 s) schaltet das Display an/aus.
- Webinterface „Display“: neue Gruppen „Uhrzeit & Nachtmodus“ und „Taster“, Seiten „Nur Heute“ und
  „Nur WLAN-QR-Code“, Schalter „WLAN-QR-Code im Wechsel“.

### Geändert
- **Größere App-Partition** (`min_spiffs.csv`: 2 × 1,9 MB statt 2 × 1,25 MB) – die Firmware war über
  1,25 MB gewachsen. Die Einstellungen (NVS) liegen an derselben Stelle und bleiben erhalten. Einmal per
  USB flashen (`pio run -t upload` oder die Komplett-Datei aus dem Release), weil sich die
  Partitionstabelle ändert.

## [3.13] – 19.10.2026

### Neu
- **Live-Vorschau des Displays** im Webinterface: Der aktuelle Displayinhalt (OLED oder TFT, in Farbe)
  erscheint in einem kleinen „Displayrahmen“ und wird alle 2 s aktualisiert (nur bei geöffnetem Abschnitt).
- **Ereignis-Hinweise auf dem Display** (4 s, abschaltbar): neues WLAN-Gerät (mit Name), Gerät getrennt,
  Kabel gesteckt/gezogen, Router-WLAN verbunden/getrennt.

### Geändert
- **Display-Abschnitt neu gestaltet**: oben Zustand mit Typ und Anschluss, Einstellungen in zwei Gruppen
  („Hardware“ und „Anzeige“), Anschlussplan eingeklappt, kompakte Schalter statt großer Kacheln,
  Versatz X/Y in einer Zeile, Seite und Wechselzeit nebeneinander.

## [3.12] – 19.10.2026

### Neu
- Display-Seite **„System“**: CPU-Last je Kern und RAM-Auslastung als farbige Balken (grün, ab 60 %
  orange, ab 85 % rot), freier RAM, Laufzeit und – falls gemessen – die Versorgungsspannung (im großen
  TFT-Layout zusätzlich Chip und Takt). Läuft im automatischen Wechsel mit oder fest über „Nur System
  (CPU, RAM)“.

## [3.11.2] – 19.10.2026

### Behoben
- Serielle Konsole: Die Eingabe war nicht zu sehen, weil der Filter für Absturzmeldungen im Monitor nur
  vollständige Zeilen anzeigt. Der Monitor zeigt die Eingabe wieder selbst an (`monitor_echo`), und die
  Firmware bestätigt jeden erkannten Befehl mit einer Zeile `> befehl`.

## [3.11.1] – 19.10.2026

### Behoben
- Serielle Konsole: Die Firmware zeigt jedes empfangene Zeichen jetzt selbst an (statt des lokalen
  Echos des Monitors). So ist sichtbar, ob die Eingabe wirklich beim ESP32 ankommt. Ein Befehl wird
  außerdem nach 2 s ohne Zeilenende ausgeführt (Monitore, die kein Enter senden).

## [3.11] – 19.10.2026

### Neu
- Display-Einstellung **„Anzeige“**: Seiten automatisch wechseln oder eine Seite fest anzeigen
  (Webinterface-Adresse, Datenrate oder WLAN). Bei fester Seite erscheint ein Hinweis (z. B. kein Kabel)
  trotzdem im Wechsel; die Seitenpunkte in der Kopfzeile entfallen.
- Display-Einstellung **„Wechsel alle“**: 3, 5, 10, 20 oder 30 Sekunden pro Seite.

## [3.10.1] – 19.10.2026

### Behoben
- Serielle Konsole: Eingetippte Befehle waren nicht zu sehen und wurden von der Statuszeile
  unterbrochen. `platformio.ini` schaltet jetzt `monitor_echo` (und LF als Zeilenende) ein, die
  Statuszeile pausiert, während ein Befehl getippt wird, und die Rücktaste funktioniert.

### Neu
- `diag off|on|<Sekunden>`: Statuszeile ausschalten oder Abstand ändern (wird gespeichert).
- Hinweis beim Start: „'help' + Enter zeigt die Befehle“.

## [3.10] – 19.10.2026

### Neu
- **Helligkeitsregler** fürs Display im Webinterface (10–100 %). Änderungen sind beim Verschieben sofort
  zu sehen und werden beim Loslassen gespeichert; „Abdunkeln nach 1 Minute“ nutzt ein Viertel der
  eingestellten Helligkeit.
  - OLED: über den Kontrast (Pixelstrom) des SSD1306/SSD1315
  - TFT: echtes Dimmen per PWM, wenn BL des Moduls an TXD (GPIO17) hängt und „Hintergrundlicht an TXD“
    eingeschaltet ist; sonst über dunklere Farben

## [3.9] – 19.10.2026

### Neu
- **Systemstatus in der seriellen Konsole**: Befehl `status` (oder `s`) zeigt Laufzeit, Grund des letzten
  Starts (inkl. Brownout), Chip, Flash, Firmware-Größe, **CPU-Last je Kern** (Balken, gemessen über die
  FreeRTOS-Laufzeitstatistik) mit den aktivsten Tasks, RAM, Einstellungsspeicher, Versorgungsspannung,
  LAN/WLAN, Adresse des Webinterface und Display. Wird 15 s nach dem Start einmal automatisch ausgegeben.
- `tasks` (oder `t`): alle Tasks mit Kern, CPU-Anteil und freiem Stack.
- **Optionale Messung der 5-V-Versorgung** über einen Spannungsteiler (2 × 10 kΩ) an IO39: `vmon on|off`,
  Kalibrierung mit `vmon cal <Volt>`; Warnung unter 4,6 V.
- Die Statuszeile alle 10 s zeigt zusätzlich die CPU-Last je Kern (und die Versorgungsspannung, falls
  gemessen).
- Warnung beim Start, wenn der letzte Neustart durch Unterspannung (Brownout) ausgelöst wurde.

## [3.8.1] – 19.10.2026

### Behoben
- TFT blieb nach **„Um 180° drehen“** (und anderen TFT-Einstellungen) **weiß**, bis die Stromversorgung
  getrennt wurde. Drehung, Versatz und Farben werden jetzt sofort ohne Neustart übernommen (das Display
  wird neu initialisiert, inklusive Hardware-Reset); nur ein Wechsel des Displaytyps startet die Bridge neu.
- TFT/OLED konnte nach einer Störung auf den Leitungen auf einer Seite **hängen bleiben**: Ausrichtung,
  Farbformat und Adressierung werden jetzt bei jedem Bild erneut gesendet, das TFT bekommt alle 30 s
  „Schlafmodus aus/Anzeige an“. Vor dem Einschalten schreibt die Firmware ein schwarzes Bild.
- SPI-Takt des TFT von 16 auf 8 MHz gesenkt (zuverlässiger mit Steckbrett-Kabeln).

## [3.8] – 19.10.2026

### Neu
- **Farb-TFT-Displays mit ST7735** (SPI): 1,8″ 160×128, 1,44″ 128×128 und 0,96″ 160×80.
  Anschluss: SCL/SCK = GPIO32, SDA/MOSI = GPIO33, DC = IO4, CS = IO14, RES = GPIO5, BL an 3V3.
  Dieselben Seiten in Farbe (Kopfzeile in der Farbe der Betriebsart, Download blau, Upload orange,
  Warnungen rot); größeres Layout mit großen Werten und breitem Verlauf bei 160×128 und 128×128.
  Bildspeicher mit 16-Farben-Palette (höchstens 10 KB RAM, nur wenn ein TFT gewählt ist).
- Webinterface „Display“: **Auswahl des Displaytyps** (OLED, drei TFT-Größen, keins) mit dem Anschluss
  für den gewählten Typ; für TFTs Versatz X/Y, Rot/Blau vertauschen und Farben invertieren, mit
  Voreinstellungen je Größe.

### Geändert
- Display-Treiber nach `src/display.h` verschoben (gemeinsamer Zeichen-Code für OLED und TFT).

## [3.7] – 19.10.2026

### Neu
- **Optionales OLED-Display** (128×64, SSD1306 oder SSD1315, I²C an SDA = GPIO33 „485_EN“,
  SCL = GPIO32 „CFG“, VCC 3V3). Wird beim Start automatisch erkannt; eigener kleiner Treiber und
  eigene Schrift, keine externe Bibliothek (rund 8 KB).
  - Seiten alle 5 s: Adresse des Webinterface, Datenrate am LAN-Port (groß, mit Verlauf), WLAN
    (Signal in den Client-Betriebsarten, Anzahl und Namen der Geräte in den Access-Point-Betriebsarten);
    zusätzlich eine Hinweisseite, wenn etwas nicht stimmt
  - Startbild mit Firmware-Version; die Sprache des Displays folgt dem Webinterface
  - Einbrennschutz: Inhalt verschiebt sich jede Minute um wenige Pixel, Abdunkeln nach 1 Minute,
    wieder hell bei Ereignissen (Kabel, WLAN, neue Geräte) und beim Öffnen des Webinterface
- Abschnitt **„Display“** im Webinterface: Erkennungsstatus mit Anschlusshinweis, an/aus, Abdunkeln,
  Drehen um 180°.
- `tools/gen_font.py` erzeugt die Schrift fürs Display (Grundlage: LCD_FONT aus luma.core, MIT).

## [3.6.2] – 08.10.2026

### Behoben
- Firewall: Beim Ausschalten der Firewall wurde der ganze Bereich abgeblendet, auch der Zähler der
  gesperrten Pakete und der Knopf „Firewall speichern“ (ein HTML-Element war nicht geschlossen).
  Jetzt werden nur die Optionen abgeblendet; Zähler und Knopf bleiben normal.

## [3.6.1] – 07.10.2026

### Behoben
- **Leere Seite im Webinterface** nach dem Update auf 3.6: Die Startseite (inzwischen über 50 KB) wurde
  vor dem Senden komplett im RAM zusammengesetzt; fehlte dafür ein ausreichend großer freier
  Speicherblock, blieb das Ergebnis leer. Die Seite wird jetzt in Teilen gesendet (chunked transfer),
  jeder Abschnitt entsteht erst unmittelbar vor dem Senden.

## [3.6] – 07.10.2026

### Geändert
- **Neuer Kopfbereich im Webinterface**:
  - Abbildung des WT32-ETH01 mit Live-Status-LEDs (LAN-Verbindung grün, Datenverkehr gelb blinkend,
    WLAN blau)
  - **auffälliges Banner der Betriebsart** mit Piktogramm und eigener Farbe je Modus (NAT blau,
    Bridge grün, Access Point NAT lila, Access Point Bridge orange); ein Klick öffnet die Auswahl der
    Betriebsart
  - **drei Statuskacheln**: LAN-Port bzw. Uplink, Router-WLAN bzw. WLAN-Geräte und aktuelle
    Datenrate, jeweils mit farbigem Statuspunkt
- **Aufklappbare Einstellungen**: Router-WLAN, Betriebsart, Firewall, Einrichtungs-WLAN und
  Webinterface-Passwort sind auf- und zuklappbare Abschnitte mit Piktogramm und Status-Badge
  (z. B. Firewall „aktiv“, Passwort „gesetzt“). Der Browser merkt sich, welche Abschnitte offen sind;
  Links wie „Passwort festlegen“ öffnen den passenden Abschnitt.
- Access-Point-Betriebsarten: Die Warnhinweise zum offenen WLAN springen jetzt zur Betriebsart, wo Name
  und Passwort festgelegt werden.

## [3.5] – 07.10.2026

### Geändert
- **Firewall-Bereich überarbeitet**: Jede Option ist eine Kachel mit Piktogramm und Schiebeschalter;
  „Firewall aktiv“ ist grün hervorgehoben, die übrigen Optionen sind bei ausgeschalteter Firewall
  abgeblendet.
- **Bis zu 32 eigene Regeln** (vorher 16). Angezeigt werden nur die vorhandenen Regeln, weitere kommen
  per „+ Regel hinzufügen“ dazu. Jede Regel lässt sich nach oben/unten verschieben (die Reihenfolge
  zählt) und löschen. „Sperren“ erscheint rot, „Erlauben“ grün; ausgeschaltete Regeln sind abgeblendet.
- „Alles andere“ und der Zähler der gesperrten Pakete haben eigene Kacheln.
- Zugelassene WLAN-Geräte: Die MAC-Liste hat eine eigene Beschriftung mit mehr Abstand; verbundene
  Geräte lassen sich per Antippen übernehmen.

## [3.4] – 06.10.2026

### Neu
- **Geräte im Heimnetz** (Betriebsart Access Point als Bridge): Tabelle mit IP-Adresse, Gerätename,
  Hersteller, MAC-Adresse und „zuletzt gesehen“. Die Bridge erkennt die Geräte passiv an ihren
  Rundsendungen am LAN-Port (ARP, DHCP, Multicast); Geräte erscheinen, sobald sie etwas senden, Namen
  bei der nächsten Adressvergabe. Bis zu 32 Geräte; der Router wird als solcher gekennzeichnet.

### Behoben
- Access Point als Bridge: DHCP-Anfragen von Geräten im Heimnetz landen nicht mehr in der Infotabelle
  der WLAN-Geräte (konnten dort Namen und Restlaufzeiten der WLAN-Geräte verdrängen).

## [3.3] – 06.10.2026

### Neu
- **Live-Datenrate am LAN-Port** in der LAN-Karte: aktueller Download und Upload, Diagramm der letzten
  2 Minuten mit beschrifteter Skala (Mbit/s bzw. kbit/s), Höchstwerte und Datenmenge seit dem Start. Funktioniert in allen vier
  Betriebsarten (Download = zum LAN-Gerät in den Client-Betriebsarten, vom Router in den
  Access-Point-Betriebsarten). Die Firmware zählt dafür nur die Bytes pro Frame; die Rate wird einmal
  pro Sekunde berechnet.

## [3.2] – 06.10.2026

### Neu
- **Optionaler Passwortschutz für das Webinterface** (Abschnitt „Passwort für dieses Webinterface“).
  Ist ein Passwort gesetzt, fragt jede Seite auf einer Anmeldeseite danach; danach bleibt der Browser
  über ein zufälliges Sitzungs-Cookie angemeldet (24 Stunden ohne Nutzung, Knopf „Abmelden“).
  Gespeichert wird nur ein gesalzener SHA-256-Hash des Passworts. Nach 5 Fehlversuchen ist die
  Anmeldung eine Minute gesperrt.
- In den Access-Point-Betriebsarten weist ein Hinweis oben auf der Seite auf ein fehlendes Passwort
  hin, weil das Webinterface dort auch aus dem Heimnetz erreichbar ist.

### Geändert
- Der **Notfall-Reset** (3-mal Strom aus/an) entfernt jetzt auch das Passwort des Webinterface.

## [3.1] – 06.10.2026

### Neu
- **Mehr Infos zu verbundenen Geräten** (WLAN-Geräte in den Access-Point-Betriebsarten, Gerät am
  LAN-Port im NAT- und Bridge-Modus):
  - **Gerätename** (z. B. „Thorstens-iPhone“), gelesen aus der DHCP-Anfrage des Geräts (Option 12
    bzw. 81)
  - **Hersteller** anhand des MAC-Präfixes (eingebaute Tabelle mit rund 8.700 Präfixen gängiger
    Heimnetz-Hersteller); zufällige Adressen erscheinen als **„Private MAC“**
  - **Verbunden seit** (WLAN-Geräte), **Signalbalken** und **WLAN-Standard** (802.11b/g/n)
  - **Restlaufzeit der DHCP-Vergabe**: bei NAT und AP-NAT vom eigenen DHCP-Server, in den
    Bridge-Modi aus der Bestätigung des Routers
  - AP-Bridge: Die vom Router vergebene IP-Adresse wird jetzt ebenfalls angezeigt
- Die Auswahl für die MAC-Liste der Firewall zeigt die Gerätenamen.
- `tools/gen_oui.py` erzeugt die Herstellertabelle neu aus der offiziellen IEEE-Liste.

### Geändert
- **Projektname ist jetzt WT32-ETH01 NetBridge** (statt „WT32 NetBridge“), damit man das Projekt bei
  der Suche nach dem Board leichter findet. Titel im Webinterface, serielle Ausgabe, Dokumentation,
  Banner und Vorschaubild verwenden den neuen Namen.
- **Das Einrichtungs-WLAN heißt jetzt `WT32-ETH01-NetBridge-Setup`**, der Name im Router
  `wt32-eth01-netbridge` (z. B. `http://wt32-eth01-netbridge.fritz.box`). Wer den WLAN-Namen nie
  geändert hat, sieht das Einrichtungs-WLAN nach dem Update unter dem neuen Namen; ein selbst
  gewählter Name bleibt erhalten.
- Kombinierte Firmware-Datei in Releases: `wt32-eth01-netbridge-vX.Y-full.bin`.

### Behoben
- Keine Fehlermeldungen `nvs_get_blob ... NOT_FOUND` mehr beim Start, solange keine Firewall-Regeln gespeichert sind.

## [3.0] – 06.10.2026

### Geändert
- **Neuer Projektname: WT32 NetBridge** (vorher „WT32-ETH01 Ethernet-WLAN-Bridge“), weil die
  Firmware inzwischen in beide Richtungen arbeitet (WLAN-Client und Access Point).
  GitHub-Repository: `WT32-ETH01-NetBridge`.
- Webinterface-Titel, serielle Ausgabe und Dokumentation verwenden den neuen Namen.
- **Standardname des Einrichtungs-WLANs ist jetzt `WT32-NetBridge-Setup`**, der Gerätename im Router
  `wt32-netbridge` (z. B. `http://wt32-netbridge.fritz.box`). Wer den WLAN-Namen nie geändert hat,
  sieht das Einrichtungs-WLAN nach dem Update unter dem neuen Namen; ein selbst vergebener Name bleibt.
- Zusammengefügte Firmware-Datei in den Releases: `wt32-netbridge-vX.Y-full.bin`.

## [2.9.1] – 06.10.2026

### Geändert
- In den Access-Point-Betriebsarten entfällt der separate Abschnitt „WLAN (Access Point)“ unten; Name
  und Passwort stehen (und ändern sich) nur noch bei der Betriebsart unter „WLAN des Access Points“.
  Die Links in den Warnhinweisen springen dorthin. In den Client-Betriebsarten bleibt der Abschnitt
  „Einrichtungs-WLAN“ erhalten.

## [2.9] – 06.10.2026

### Neu
- **Captive Portal** für das Einrichtungs-WLAN: Nach dem Verbinden öffnen Handys und Laptops die
  Einrichtungsseite automatisch (iOS-Anmeldefenster, Android „Im Netzwerk anmelden“,
  Windows/macOS-Hinweis). Die Bridge beantwortet im Einrichtungs-WLAN alle DNS-Anfragen mit
  192.168.4.1 und leitet die Verbindungstests der Betriebssysteme auf die Einrichtungsseite um.
- Nur in den Client-Betriebsarten (NAT, Bridge); in den Access-Point-Betriebsarten ist das WLAN ein
  normales Netz, dort funktioniert DNS wie gewohnt.
- Diagnosezeile im seriellen Log alle 10 s (Betriebsart, Router-Verbindung und Verbindungsversuche,
  verbundene WLAN-Geräte, Kanal, freier Speicher).

## [2.8] – 06.10.2026

### Neu
- Option **„Offenes WLAN ohne Passwort“** als eigener Haken, sowohl in den WLAN-Einstellungen als
  auch direkt bei den Access-Point-Betriebsarten. Ist er gesetzt, verschwinden die Passwortfelder und
  eine rote Warnung erklärt die Risiken (jeder kann sich verbinden, unverschlüsselt, im Bridge-Modus
  Zugriff aufs Heimnetz) mit dem Tipp, die Firewall einzuschalten.
- Solange das WLAN bewusst offen ist, bleibt oben im Webinterface ein dauerhafter (nicht blinkender)
  roter Hinweis sichtbar.

### Geändert
- Die Access-Point-Betriebsarten laufen jetzt auch mit offenem WLAN, aber nur, wenn es ausdrücklich so
  gewählt wurde. Wird später ein Passwort gesetzt, ist das offene WLAN wieder aus.

## [2.7] – 06.10.2026

### Neu
- WLAN-Name und Passwort des Access Points lassen sich direkt bei der Auswahl einer
  Access-Point-Betriebsart eintragen (die Felder erscheinen unter den Karten); ein separater Schritt
  ist nicht mehr nötig.
- **Webinterface im Modus Access Point (Bridge)**: Die Bridge holt sich jetzt per DHCP eine eigene
  Adresse vom Router und bleibt darüber erreichbar – aus dem Heimnetz und aus ihrem WLAN (z. B.
  `http://wt32-bridge.fritz.box`). Frames an die Bridge selbst gehen an ihren eigenen TCP/IP-Stack,
  alle anderen werden weiterhin durchgereicht.
- Gerätename `wt32-bridge` im Router (Client- und Access-Point-Betriebsarten).

### Geändert
- Die Warnung beim Modus Access Point (Bridge) erklärt jetzt, wo das Webinterface zu finden ist,
  statt zu sagen, dass es nicht mehr erreichbar ist.

## [2.6.1] – 06.10.2026

### Behoben
- Das Einrichtungs-WLAN war kaum erreichbar (Paketverlust, Webinterface lud nicht), solange das
  Router-WLAN nicht gefunden wurde: Die Bridge versuchte pausenlos neu zu verbinden, und jeder
  Versuch durchsucht mit demselben Funkteil alle WLAN-Kanäle. Die Verbindungsversuche kommen jetzt mit
  wachsendem Abstand (10 s, 20 s, 40 s … bis 120 s) und suchen, sobald der Router bekannt ist, nur auf
  dessen Kanal; jeder dritte Versuch sucht auf allen Kanälen, falls der Router den Kanal gewechselt
  hat.

### Neu
- Das Webinterface zeigt, warum die Verbindung zum Router scheitert (nicht gefunden / Passwort falsch)
  und wann der nächste Versuch folgt.

## [2.6] – 05.10.2026

### Neu
- **Einfache Firewall** (Abschnitt „Firewall“ im Webinterface, gilt sofort):
  - Schalter: „Nur Internet, kein Heimnetz“, „Webinterface der Bridge sperren“, „WLAN-Geräte
    voneinander trennen“ (Access-Point-Betriebsarten).
  - Bis zu 16 eigene Regeln: sperren/erlauben, Protokoll, Ziel-IP/-Netz, Port/Portbereich,
    Trefferzähler.
  - Grundregel für alles andere: erlauben oder sperren.
  - MAC-Liste für die Access-Point-Betriebsarten; verhindert das Selbstaussperren.
  - IPv6 wird bei aktiver Firewall gesperrt; Zähler für gesperrte Pakete.
- In den Bridge-Betriebsarten werden Router und DNS aus DHCP gelernt, damit sie bei „Nur Internet“
  erreichbar bleiben.

## [2.5] – 05.10.2026

### Neu
- **Access Point – eigenes WLAN-Netz (NAT)**: LAN-Port als Uplink zum Router (DHCP-Client), eigenes
  WLAN mit DHCP und NAT für bis zu ca. 8 Geräte, der DNS-Server des Routers wird weitergegeben. Das
  Webinterface bleibt unter `192.168.4.1` und über die IP der Bridge im Heimnetz erreichbar.
- **Access Point – WLAN direkt im Heimnetz (Bridge)**: Weiterleitung auf Ebene 2 zwischen Ethernet
  und Access Point (wie Espressifs `eth2ap`); die WLAN-Geräte bekommen ihre Adressen vom Router.
  Auffällige Warnung, dass das Webinterface danach nicht mehr erreichbar ist; das Umschalten
  verlangt eine ausdrückliche Bestätigung.
- **Notfall-Reset**: 3-mal hintereinander Strom aus/an (jeweils innerhalb von 10 s) setzt die
  Betriebsart auf NAT zurück.
- Der Name des WLANs der Bridge lässt sich im Webinterface ändern („WLAN-Name“).
- Webinterface in den Access-Point-Betriebsarten: Uplink-Infos (IP der Bridge im Heimnetz, Gateway)
  und Liste der verbundenen WLAN-Geräte (IP, MAC, Signal).

### Geändert
- Die Access-Point-Betriebsarten lassen sich erst wählen, wenn ein WLAN-Passwort gesetzt ist.
- Beim Ändern der WLAN-Einstellungen kann das Passwortfeld leer bleiben, dann bleibt das bisherige
  Passwort erhalten.

## [2.4] – 30.09.2026

### Neu
- Komplettes Webinterface zusätzlich auf **Englisch**, einschließlich aller Ergebnis- und
  Fehlerseiten und der per JavaScript erzeugten Texte.
- Sprachumschalter mit kleinen Flaggen-Buttons (DE / EN) oben rechts. Die Wahl wird ein Jahr lang
  im Browser gespeichert (Cookie); ohne Wahl gilt die Sprache des Browsers.
- `tools/release.sh`: baut die Firmware und legt einen GitHub-Release mit den Firmware-Dateien an
  (`bootloader.bin`, `partitions.bin`, `boot_app0.bin`, `firmware.bin`, eine zusammengefügte
  `-full.bin`, falls esptool vorhanden ist, und `SHA256SUMS.txt`) sowie zweisprachigen
  Release-Notizen aus den Changelogs.

### Geändert
- `/status` meldet zusätzlich, ob das Einrichtungs-WLAN offen ist (`apOpen`).

## [2.3] – 30.09.2026

### Geändert
- Das Einrichtungs-WLAN startet jetzt **ohne Passwort** (offen), bis im Webinterface ein Passwort
  festgelegt wird. `SETUP_AP_PASSWORD` in `src/main.cpp` ist standardmäßig leer; wer selbst baut,
  kann dort weiterhin ein festes Start-Passwort eintragen.
- Der Button im Abschnitt „Einrichtungs-WLAN“ heißt „Passwort festlegen“, solange kein Passwort
  gesetzt ist.

### Neu
- Auffällige, pulsierende rote Warnung oben im Webinterface, solange das Einrichtungs-WLAN offen
  ist, mit Link zum Passwortformular. Das Formular ist ebenfalls rot hervorgehoben.
- Warnung in der seriellen Ausgabe, wenn das Einrichtungs-WLAN offen ist.

## [2.2] – 30.09.2026

### Neu
- Das Passwort des Einrichtungs-WLANs lässt sich im Webinterface ändern (Abschnitt
  „Einrichtungs-WLAN“). Es wird im Flash gespeichert und bleibt bei Firmware-Updates erhalten.
- Warnung im Webinterface und in der seriellen Ausgabe, solange noch das Standard-Passwort des
  Einrichtungs-WLANs aktiv ist.
- Prüfung der Passwortregeln: 8 bis 63 druckbare ASCII-Zeichen, doppelte Eingabe.

### Geändert
- `SETUP_AP_PASSWORD` in `src/main.cpp` ist jetzt nur noch der Standardwert. Er gilt, bis ein
  eigenes Passwort gesetzt ist, und nach dem Löschen des Flash.

## [2.1] – 30.09.2026

### Neu
- Betriebsart **Bridge**: Das LAN-Gerät bekommt seine IP-Adresse direkt vom Router
  (MAC-Umschreibung, ein Gerät, nur IPv4). Zusätzlich zu NAT im Webinterface wählbar.
- Betriebsarten als Karten mit Piktogrammen und Angabe der Datenrate.
- Infos zum Gerät am LAN-Port: IP, MAC, Link-Geschwindigkeit/Duplex, Verbindungsdauer,
  Paketzähler im Bridge-Modus.
- Versionsnummer im Webinterface, in der seriellen Ausgabe und in `/status`.
- Projektbeschreibung und Tutorial auf Deutsch und Englisch, MIT-Lizenz.

### Behoben
- Die WLAN-Suche funktioniert jetzt auch, solange noch keine Router-Verbindung besteht
  (Verbindungsversuche werden während des Scans angehalten, der Scan läuft asynchron).
- Der DHCP-Server am Ethernet-Port startete nicht (fehlendes `ESP_NETIF_FLAG_AUTOUP`).
- Der DNS-Server wurde nicht korrekt an die DHCP-Clients weitergegeben.
- Der Oszillator des LAN8720 (GPIO16) wird eingeschaltet, bevor der EMAC startet.

## [2.0] und älter

Nur NAT-Modus, nicht im Detail dokumentiert. Die letzte reine NAT-Version liegt in
`backup/main_nat_only.cpp`.
