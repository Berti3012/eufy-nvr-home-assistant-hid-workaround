# Wo was auf GitHub posten – genaue Reihenfolge

## Empfohlene Reihenfolge

1. Eigenes Repository anlegen und dieses Paket hochladen.
2. Link des eigenen Repositories in den vorbereiteten Texten ersetzen.
3. In Upstream-Issue #1477 einen **englischen Kommentar** posten.
4. Zusätzlich im Upstream-Repository eine **Discussion → Show and tell** erstellen.
5. Optional: Im eigenen Repository ein neues Issue als Feedback-/Tracking-Thread anlegen.

---

# A. Eigenes Repository anlegen

Du befindest dich auf:

`https://github.com/repos`

1. Rechts oben auf den grünen Button **New repository** klicken.
2. Bei **Owner** deinen GitHub-Account auswählen.
3. Repository name:
   `eufy-nvr-home-assistant-hid-workaround`
4. Description, z. B.:
   `Hardware workaround for Eufy T8N00 / S4 live view in Home Assistant using NVR HDMI and ESP32-S3 USB HID control.`
5. **Public** auswählen.
6. **Add a README file NICHT aktivieren**, weil das Paket bereits eine README enthält.
7. **Create repository** anklicken.

Danach:

1. Im neuen Repository **Add file** → **Upload files**.
2. Den Inhalt dieses Pakets hochladen.
   Am besten das ZIP lokal entpacken und die Ordner/Dateien hochladen, nicht nur die ZIP-Datei.
3. Unten **Commit changes**.

Danach die URL deines Repositories kopieren, z. B.:

`https://github.com/DEIN-ACCOUNT/eufy-nvr-home-assistant-hid-workaround`

Diese URL in den Dateien unter `posts/` anstelle von:

`https://github.com/YOUR-USER/eufy-nvr-home-assistant-hid-workaround`

einsetzen.

---

# B. Kommentar in Issue #1477

Upstream:

`fuatakgun/eufy_security`

Issue:

`#1477 – Eufy T8N00 / NVR S4 Max and E340 doorbell streams stay in PREPARING...`

Klickweg:

1. Repository `fuatakgun/eufy_security` öffnen.
2. Oben **Issues** anklicken.
3. In der Suche `1477` eingeben.
4. Issue #1477 öffnen.
5. Ganz nach unten scrollen.
6. In **Leave a comment** den Inhalt aus
   `posts/COMMENT_ISSUE_1477_EN.md`
   einfügen.
7. Vorher unbedingt `YOUR-USER` durch deinen GitHub-Namen ersetzen.
8. **Comment** anklicken.

**Englischen Text posten.**
Die deutsche Datei ist nur für dein Verständnis.

---

# C. Allgemeiner neuer Upstream-Beitrag

Im Repository `fuatakgun/eufy_security` ist die Erstellung neuer Issues derzeit eingeschränkt.

Deshalb NICHT versuchen, einen zweiten Upstream-Issue zu erzwingen.

Stattdessen:

1. `fuatakgun/eufy_security` öffnen.
2. Oben **Discussions** anklicken.
3. **New discussion** anklicken.
4. Kategorie **Show and tell** auswählen.
5. Titel:
   `Workaround: Eufy T8N00 / S4 live view in Home Assistant via HDMI + ESP32-S3 USB HID`
6. Inhalt aus
   `posts/DISCUSSION_SHOW_AND_TELL_EN.md`
   einfügen.
7. `YOUR-USER` durch deinen GitHub-Namen ersetzen.
8. Discussion veröffentlichen.

Das ist für einen allgemeinen Workaround sogar passender als ein zweiter Fehler-Issue.

---

# D. Wenn du trotzdem ausdrücklich ein neues Issue möchtest

Dann im **eigenen neuen Repository**:

1. Eigenes Repository öffnen.
2. Oben **Issues**.
3. **New issue**.
4. Titel:
   `Workaround project tracking: T8N00 / S4 → Home Assistant via HDMI + ESP32-S3 HID`
5. Inhalt:
   `posts/OPTIONAL_OWN_REPO_ISSUE_EN.md`
6. **Submit new issue**.

Dieses Issue dient dann als Feedback- und Projekt-Tracking-Thread.

---

# Welche Texte wirklich veröffentlichen?

## Upstream Issue #1477
POSTEN:
`COMMENT_ISSUE_1477_EN.md`

## Upstream Discussion / Show and tell
POSTEN:
`DISCUSSION_SHOW_AND_TELL_EN.md`

## Eigenes Repository – optionales Issue
POSTEN:
`OPTIONAL_OWN_REPO_ISSUE_EN.md`

Die jeweiligen `_DE.md`-Dateien sind deine deutsche Übersetzung zum Gegenlesen.
