# Dr. Barlo Liverpool Custom v1.0 (Windows 64-bit VST3)

Kabinsiz (Amp Head - Barlo Reactive 212 v1.1 veya harici IR'lar icin tasarlanmis), gercek kapali devre **Global NFB + Presence**, **gercek statik & dinamik B+ voltaj merdiveni (Power -> LTP -> Preamp)** ve **Stancor / Pacific Hi-Fi OT** ile tamamen beyaz-kutu algoritmik **Trainwreck Liverpool / Express** hibrit VST3 eklentisi.

## Ozellikler
- **Gercek Statik + Dinamik B+ Besleme Merdiveni:**
  - `SS = 1.00` (~355-388V), `GZ34 = 0.94` (~20-23V statik dusus), `EZ81 = 0.89` (~36-40V statik dusus).
  - Statik dusus ve yuk altindaki dinamik sag, RC ayirma filtreleriyle gercek devre gibi **Guc Katindan -> LTP Faz Ceviriciye -> V2a & V1 Preamp** esiklerine kadar dagitilir; on panelde canli **B+ Voltaj** ve **B+ SAG** gostergesi bulunur.
- **3 Kademeli Trainwreck Preamp:**
  - `HI / LO (-6 dB)` giris + `V1: 12AX7 / 5751` anahtari.
  - `V1a` -> **Volumden ONCE** 33k/500pF FMV Ton Kati (`TREBLE / MIDDLE / BASS`) -> `VOLUME` + 3 konumlu **`BRIGHT` (`OFF / 100 pF / 500 pF`)** -> `V1b` -> `10k` katotlu `V2a` asimetrik/soguk kirpici.
- **Kapali Devre Global NFB + Gercek `PRESENCE`:**
  - 8 ohm cikis trafosu ucundan (elektriksel hoparlor empedansiyla) donen 100k NFB; `PRESENCE` dogrudan NFB yolundaki tizleri saseye akitarak calisir.
- **4 Modlu Katot Bias Guc Kati & Pacific/Stancor Hi-Fi OT:**
  - `18W 2xEL84` (Stancor/Pacific 5.2k OT + `EZ81` / `SS`)
  - `30W 4xEL84` (Stancor/Pacific 5.2k OT + `GZ34` / `SS` — Gercek Liverpool 30)
  - `30W 2x5881` (Pacific Hi-Fi Express OT + `GZ34` / `SS`)
  - `36W 2xEL34` (Pacific Hi-Fi Express OT + `GZ34` / `SS`)
- **Studyo Kati:** `OS: 2x / 4x / 8x` + `AUTO 8x MIXDOWN`, `7-Bant Gyrator GE-7 (PRE/POST/OFF)` ve `666 Hz Cift Shelf (PRE/POST/OFF)`.
