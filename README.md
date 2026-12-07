<div align="center">
  <!-- Title: -->
  <a href="https://github.com/uwo-fast">
    <img src="https://github.com/uwo-fast/.github/blob/main/branding/FAST%20Logo%20Orange%20on%20White%20Transparent.png" height="100">
  </a>
  <h2><a href="https://github.com/uwo-fast/Slice_THRM"> Slice THRM </a></h2>
  <!-- Labels: -->
  <!-- First row: -->
  <a href="https://github.com/uwo-fast/.github/blob/main/collaborating.md">
    <img src="https://img.shields.io/badge/Collaborators-Welcome-lightgreen" alt="Collaborators">
  </a>
  <a href="https://github.com/uwo-fast/.github/blob/main/contributing.md">
    <img src="https://img.shields.io/badge/Contributions-Welcome-lightgreen" alt="Contributions">
  </a>
  <a href="https://www.appropedia.org/Category:FAST_literature_reviews">
    <img src="https://img.shields.io/badge/Appropedia-Lit_Review-white" alt="Appropedia">
  </a>
  <a href="https://certification.oshwa.org/">
    <img src="https://img.shields.io/badge/OSHWA-Incomplete-cc3300?style=flat-square" height="20" alt="OSHWA">
    <!-- img src="https://img.shields.io/badge/OSHWA-Certified-darkgreen?style=flat-square" height="20" alt="OSHWA" -->       <!-- img src="https://img.shields.io/badge/OSHWA-Pending-darkorange?style=flat-square" height="20" alt="OSHWA" -->
  </a>
  <a href="https://osf.io/">
    <img src="https://img.shields.io/badge/OSF-Project-lightblue" alt="OSF">
  </a>
  <a href="https://doi.org">
    <img src="https://img.shields.io/badge/Paper-Unsubmitted-ff0066" alt="Paper">
  </a>
  <!-- Second row: -->
  <br>
  <a href="https://github.com/uwo-fast/Slice_THRM/blob/main/LICENSE">
    <img src="https://img.shields.io/github/license/uwo-fast/Slice_THRM" alt="License">
  </a>
  <a href="https://github.com/uwo-fast/Slice_THRM">
    <img src="https://img.shields.io/github/repo-size/uwo-fast/Slice_THRM" alt="Repo Size">
  </a>
  <a href="https://github.com/uwo-fast/Slice_THRM/issues">
    <img src="https://img.shields.io/github/issues/uwo-fast/Slice_THRM" alt="Issues">
  </a>
  <a href="https://github.com/uwo-fast/Slice_THRM/network/members">
    <img src="https://img.shields.io/github/forks/uwo-fast/Slice_THRM?style=social" alt="Forks">
  </a>
  <a href="https://github.com/uwo-fast/Slice_THRM/stargazers">
    <img src="https://img.shields.io/github/stars/uwo-fast/Slice_THRM?style=social" alt="Stars">
  </a>
  <!-- Short description: -->
  <h3>Thermocouple Reader Slice for BREAD.</h3>
</div>


## Introduction
[Provide a brief introduction to the project, including the motivation and goals. Explain the significance and context of the research.]

## Project Overview
[Describe the project in more detail. This section can be split into subsections if necessary.]

## Hardware

Four K-type thermocouple channels, each a MAX31855K beside its screw
terminal (J3-J6 = T1-T4), on a 3.3 V rail from a MIC5225-3.3 LDO fed
by the slice's +5V. The Arduino Nano talks to them over hardware SPI
through level shifters: a 74LVC245A takes SCK and CS1-CS4 down to
3.3 V and a 74AHCT1G125 brings SO back up to 5 V. 10k pull-ups hold
CS1-CS4 high on the 5 V side, so every converter stays deselected
while the Nano is in reset.

| Nano pin | Signal | Use |
|---|---|---|
| D13 | SCK | SPI clock to all four converters |
| D12 | SO (MISO) | SPI data from the selected converter |
| D11 | - | not used (the MAX31855K is read-only) |
| D6 | CS1 | channel 1, terminal J3 (T1) |
| D7 | CS2 | channel 2, terminal J4 (T2) |
| D8 | CS3 | channel 3, terminal J5 (T3) |
| D9 | CS4 | channel 4, terminal J6 (T4) |
| D2 | E_STOP | bus pin 6 through R1 (1k); R12 (100k) pulls D2 low, so an open line reads stop |
| D5 | LED | WS2812B-4020 status LED (D1) |
| A4 / A5 | I2C_DAT / I2C_CLK | BREAD bus (J2), and J1 through the level shifter |

J1 is a 3.3 V Qwiic port behind a PCA9306 level shifter, with 4.7k
pull-ups (R10, R11) on the 3.3 V side; U9's 5 V side takes its pull-up
from the bus controller. R8 and R9, 4.7k pull-ups from the BREAD bus to
+5V, are fitted DNP. The bus I2C level is not defined fleet-wide
(bread-infra `spec/slice/slice-interface-1.md`, "Logic levels and
pull-ups"). On the default stack, Loaf_x004 and a Raspberry Pi with no
translation on the Loaf, the Pi's own pull-ups hold the bus at 3.3 V,
and a 4.7k pull-up to +5V would lift the Pi's pins above 3.3 V. Four
THRM slices fitted would also sink 3.9 mA at VOL 0.4 V, past the 3 mA
limit (TI SCPS113O §9.1.1). Fit R8 and R9 only on a 5 V stack with no
other pull-up. The board is two layers of 1 oz copper,
1.6 mm thick.

## Installation
[Provide instructions for installing any necessary software or hardware components.]

## Usage
[Explain how to use the project. Include examples and screenshots if applicable.]

### Basic Usage
[Provide basic usage instructions.]

### Advanced Usage
[Provide advanced usage instructions, including any optional features or configurations.]

## Documentation
[Link to the detailed documentation if available. Provide instructions on how to access and navigate the documentation.]

## Contributing
[Explain how others can contribute to the project. Include guidelines for submitting issues, pull requests, and any coding standards.]

### Code of Conduct
[Link to the project's code of conduct if available.]

## License
[State the license under which the project is distributed. Include a link to the full license text.]

## Acknowledgements
[Acknowledge any contributors, collaborators, funding sources, or organizations that supported the project.]

## Contact
[Provide contact information for the project maintainer(s) or lead researcher(s). Include an email address or a link to a contact form.]

---

<div align="center">
  <p>
    <img src="https://img.shields.io/badge/Developed_by-UWO--FAST-orange" alt="Developed by UWO-FAST">
    <img src="https://img.shields.io/badge/Powered_by-Open_Source-blue" alt="Powered by Open Source">
  </p>
</div>
