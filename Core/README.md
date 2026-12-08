**Selbstadaptives \& energieautarkes Vibrations-Energy-Harvesting-System (Firmware)**



Firmware- und Regelungs-Implementierung auf Basis eines \*\*STM32WB55\*\*-Mikrocontrollers zur automatischen Resonanzfrequenz-Anpassung eines elektromagnetischen Vibrations-Energy-Harvesters.



Das Projekt baut konzeptionell auf der Arbeit von **Mösch et al. (Sensors, 2020)** auf und entstand im Rahmen meiner Teamprojektarbeit \*„Portierung und Optimierung eines Adaptionsmechanismus der Resonanzfrequenz eines Energy-Harvesters“\* (Universität Bayreuth, Lehrstuhl für Mess- und Regeltechnik).



**Hinweis zu meinem Beitrag:** In diesem Repository liegt der Schwerpunkt auf **dem Software-/Firmware- und Regelungsteil** (Sensorauslese, FFT/Lookup-Auswertung, Winkelberechnung, Schrittmotorsteuerung sowie Standby-/Backup-Register-Logik).



\---



**Funktionsweise im Überblick**



1\. **Aufwachen \& Zustandswiederherstellung:** Nach einem RTC-Wake-up initialisiert der STM32WB55 die benötigte Peripherie und lädt gespeicherte System- und Regelparameter aus den **RTC-Backup-Registern** (`BKP`).



2\. **Spannungs- \& Energieprüfung:** Über `ADC1` wird die Spannung des Superkondensators gemessen und bewertet, ob ausreichend Energie für eine Anpassung vorhanden ist.



3\. **Schwingungsmessung (ADXL362):** Beschleunigungsdaten (Z-Achse) werden über **SPI1** aus dem FIFO-Stream-Puffer ausgelesen.



4\. **Frequenzbestimmung (FFT + LUT):** Mithilfe von **CMSIS-DSP** (`arm\_rfft\_fast\_f32`, `arm\_cmplx\_mag\_f32`) wird das Spektrum berechnet und über eine 21-Punkt-Lookup-Tabelle (Sub-Bin-Interpolation) der Leck-Effekt korrigiert, um die dominante Frequenz präzise zu bestimmen.



5\. **Winkelberechnung \& Motoransteuerung:** Aus der gemessenen Frequenz wird der Zielwinkel berechnet, der Energiepfad (Buck-Boost-Wandler / Schalter) aktiviert und der Schrittmotor (**STSPIN220** + **QSH2818**) per PWM (`TIM1\_CH1`) sowie GPIO-Steuersignalen verfahren.



6\. **Energiesparmodus:** Nach Abschluss der Routine werden nicht benötigte Verbraucher deaktiviert, aktuelle Zustände in den Backup-Registern gesichert und das System in den Standby-Modus versetzt.



\---



**Hardware \& Schnittstellen**



\* **Mikrocontroller:** STMicroelectronics **STM32WB55** (HAL / C)

\* **Beschleunigungssensor:** **ADXL362** (SPI1, FIFO-Stream-Modus)

\* **Schrittmotor \& Treiber:** **STSPIN220** mit **QSH2818** (PWM über `TIM1\_CH1`, Richtung/Microstepping/Enable/Standby über GPIO)

\* **Energiemanagement:** Superkondensator-Spannungsmessung über `ADC1\_IN2`, Buck-Boost- und Schalterfreigabe über GPIO, RTC-      Wake-up \& Backup-Register



\---



**Projektstruktur**



```text

├── Core/

│   ├── Inc/                  # Header-Dateien, CMSIS-DSP (arm\_math.h), Modul-Header

│   ├── Src/                  # Hauptprogramm, Sensor-, FFT/LUT-, Motor- \& ADC-Module

│   └── Startup/              # Startup-Code für STM32WB55RGVx

└── README.md

