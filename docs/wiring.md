# Wiring

Pin numbers come from the `#define` lines in
`firmware/home_automation_single_channel/home_automation_single_channel.ino`.
Supply voltage and exact module pin labels depend on the parts used - check their datasheets.

```mermaid
flowchart LR
    subgraph Arduino
        D2[D2 - BT_RX]
        D3[D3 - BT_TX]
        D8[D8 - DEVICE_PIN]
        GND[GND]
    end
    subgraph Bluetooth module
        TXD[TXD]
        RXD[RXD]
        BGND[GND]
    end
    subgraph Relay module
        IN[IN]
        RGND[GND]
    end
    LOAD[Load via relay contacts]
    TXD --> D2
    D3 --> RXD
    D8 --> IN
    GND --- BGND
    GND --- RGND
    IN -.-> LOAD
```

## Notes

- The relay is driven **LOW to switch ON** and **HIGH to switch OFF** (active-low relay module).
- The Bluetooth module's `TXD` goes to the Arduino `D2` and its `RXD` to `D3` (cross-over).
- Logic level of the Bluetooth module's `RXD` input: check your module. **(to confirm - how the original build handled this)**
- Power for the Bluetooth module, relay module and load: **(to confirm)**.
- Add a photo or Fritzing/KiCad drawing of the real circuit to `docs/images/` and link it here.
