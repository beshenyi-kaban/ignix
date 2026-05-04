# ignix

Burner Management System (BMS) firmware library, PL/M-86.

`ignix` is a control-and-safeguard library for industrial boiler / process-heater
burner management. It targets 8086/80186-class controllers (and modern 16-bit
embedded retargets) used as the burner safety processor in package boilers,
fired heaters, and process-furnace recuperators. The library implements the
sequence logic, flame safeguard, fuel valve proving, air/fuel modulation,
emergency shutdown (ESD), event journaling, and a small Modbus RTU slave
for the operator station — sized to fit within the limited program/data
memory of the underlying single-board controller.

The library is intended for systems engineered to NFPA 85 / NFPA 86 type
burner-management functional requirements and CSA B149.3-style fuel-train
proving. It does **not** itself constitute a certified safety product;
deployments must complete their own functional-safety assessment, hazard
analysis, and validation against the applicable code edition.

## Modules

| Module          | Purpose                                                  |
|-----------------|----------------------------------------------------------|
| `types`         | Common scalar / record types, units, status codes        |
| `io`            | Discrete & analog I/O abstraction over the SBC bus       |
| `runtime`       | Tick clock, soft timers, deadline scheduling             |
| `flame`         | UV / IR flame-detector signal conditioning & quality     |
| `fuel`          | Safety shutoff valve (SSOV) sequencing & proof-of-closure|
| `purge`         | Pre-purge / post-purge airflow proving sequence          |
| `ignition`      | Pilot trial-for-ignition (PTFI) and main TFI sequences   |
| `modulation`    | Firing-rate PID and air/fuel cross-limit modulator       |
| `airfuel`       | Air-fuel ratio curve (cam) interpolation                 |
| `flamesafeguard`| Master flame-safeguard interlock & lockout latch         |
| `esd`           | Emergency shutdown handler & trip-cause capture          |
| `watchdog`      | CPU watchdog, RAM/ROM self-test, output-card readback    |
| `comms`         | Modbus RTU slave (operator HMI / DCS gateway)            |
| `log`           | Event / alarm sequence-of-events (SOE) log in NVRAM      |
| `crc`           | CRC-16 (Modbus) and CRC-32 helpers                       |

## Build

The reference build uses Intel iRMX-style PL/M-86 (`PLM86`) with `LINK86`
and `LOC86`; the makefile wraps a community PL/M front-end (`plm`) for
modern hosts. See `docs/build.md`.

```
make all          # build BMS_KERNEL.LOD
make rom          # produce BMS_KERNEL.HEX (Intel HEX) for PROM burner
make sim          # link host-side simulator harness
```

## Repository layout

```
include/   Common headers / module externs
src/       Module implementations (.plm)
test/      Host-side simulator + unit harness
docs/      Build, sequence diagrams, parameter tables
```
