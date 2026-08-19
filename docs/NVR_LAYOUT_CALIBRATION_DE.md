# NVR-Layout und Kalibrierbeispiel

Der getestete NVR wurde auf nur vier Seiten reduziert:

1. Klingeln
2. Nord / West
3. Süd / Ost
4. Garage

Durch das Löschen unbenutzter Seiten wird die Navigation mit linkem/rechtem Pfeil eindeutig.

## Absolute Mittelpunkte im 4er-Raster

```text
links oben     X=8192   Y=8192
rechts oben    X=24576  Y=8192
links unten    X=8192   Y=24576
rechts unten   X=24576  Y=24576
```

## Pfeile in der randlosen Live-Ansicht

```text
Pfeil links    X=1000   Y=16384
Pfeil rechts   X=31770  Y=16384
```

Die Pfeilwerte wurden bewusst etwas von der äußersten Kreiskante nach innen versetzt, damit die Klicks sicherer treffen.

## Klingelseite im getesteten Aufbau

Zum Testzeitpunkt:
- links oben: leer (eine Klingel war vorübergehend nicht verfügbar)
- rechts oben: aktive Klingel
- links unten: aktive Klingel
- rechts unten: leer

Darum klickt die aktuelle Funktion `wakeDoorbells()` nur rechts oben und links unten.

Bei drei oder vier aktiven Klingelfeldern diese Funktion entsprechend anpassen.
