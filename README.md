# HBFS Robotics Start Stop System Remote

This is a premium remake of the original 
[p1rse](https://github.com/p1rse/robot-sumo-start-module) remote which 
is yet to be designed in KiCAD. 

This project improves upon the original in some few key areas:

- High quality Cherry MX ULP switches with RGB LEDs
- Removes pointing of the remote towards the robot
- High power OSRAM automotive infrared LED emitters
- STM32 microcontroller
- Power options ranging from Supercapacitors, Lithium cells and AAA batteries
- Charging via USB-C
- Zero Power Switch, touch to power on, auto power off
- Lighweight and sleek design
- Lanyard compatible
- OSHW Certified [TODO]

In the style of the original remote, the BOM uses a carefully curated 
list of components that were singlehandedly selected for supply chain 
availability across the world while maintaining the highest possible 
build quality.

## Power Source

As shipping batteries is difficult due to airline regulations, this remote 
uses an iPod nano 7th generation replacement battery P/Ns **616-0639** 
or **616-0640** as the preffered power source. At only 1.9mm thick, this 
Li-Ion battery is available in most places for around 20USD, while 
quantity purchases from places closer to manufacturing origins lower the 
cost of each cell down to around 5USD. As you can imagine, the total BOM 
cost of this remote sits way past its original partlist of 11USD with free 
PCBs.

Alternative power sources include Supercapacitors, AAA Batteries, and LiPo 
battery cells with directly soldered wires or JST PH connectors. These are 
available from the following suppliers:
- Supercapacitor [**ADCM-S05R5SA106RB**](https://octopart.com/part/abracon/ADCM-S05R5SA106RB)
- Adafruit LiPo P/Ns [**1578**](https://www.adafruit.com/product/1578), [**4236**](https://www.adafruit.com/product/4236), [**258**](https://www.adafruit.com/product/258)
- SparkFun LiPo P/Ns [**PRT-13854**](https://www.sparkfun.com/lithium-ion-battery-850mah.html), [**PRT-13851**](https://www.sparkfun.com/lithium-ion-battery-400mah.html)
- Akyga LiPo Cells such as the [**AKY0185**](https://www.tme.eu/en/details/aky-lp503040/rechargeable-batteries/akyga-battery/aky0185/) with wires soldered directly onto pads
- Triple AAA battery holder from Keystone [**2479**](https://www.digikey.com/en/products/detail/keystone-electronics/2479/303824)

The original design used two AA batteries. Since two standard AA batteries 
only sum up to 3V when brand new, there were not enough volts to push the 
infrared emitters very high. The original design used an electrolytic cap 
to overcome the high internal peak current and high battery resistance 
limitation.

## Constructive Variants and Part Numbers

The following part numbers have been designated to each of the constructive 
variants. The PCB board and schematic are the same for all variants, but
the BOMs differ depending on the model.

Contributions are welcome, and if someone finds a better way to power this 
remote, all 3D models are made available in the repo. For a manufacturing 
batch of 10 units, the listed price only includes the material costs, not 
logistics nor assembly costs.

| Part Number      | Power Source                | Thickness | Charging | Unit Cost (10-pack) |
|------------------|-----------------------------|-----------|----------|---------------------|
| -REMOTE-THIN     | iPod Battery 616-0639/0640  | 4MM       | USB-C    | 47.64 USD           |
| -REMOTE-SUPERCAP | 5.5V Supercapacitor         | 15MM      | USB-C    | 47.99 USD           |
| -REMOTE-JST      | JST PH LiPo Cell            | 8MM       | USB-C    | 46.92 USD           |
| -REMOTE-LIPO     | Wired LiPo Cell             | 7MM       | USB-C    | 42.40 USD           |
| -REMOTE-AAA      | AAA Batteries or NiMH Cells | 14MM      | Cell     | 34.33 USD           |

All part numbers start with **HBFS-STARTSTOP**. As such, the full P/N for
the Super Capacitor version would be **HBFS-STARTSTOP-REMOTE-SUPERCAP**.

### HBFS-STARTSTOP-REMOTE-THIN

This is the flagship model at only 4mm thick.

### HBFS-STARTSTOP-REMOTE-SUPERCAP

This is the variant where we live in the future and uses a SuperCapacitor. 
Quick to re-charge, carry, and fly with. On the thicker side.

### HBFS-STARTSTOP-REMOTE-JST

This variant includes the JST PH battery connector commmon on many Li-Po 
cells available from SparkFun or Adafruit.

### HBFS-STARTSTOP-REMOTE-LIPO

This variant includes pads to directly solder battery cell wires such as 
ones from the Akyga battery. There are precautions to take when handling 
loose battery wires. Use this option at your own risk. The battery cell 
is recommended to be protected by its own separate BMS circuit. If you 
have no idea what that is, this may be a strong indicator to **pick any 
of the other constructive variants**.

### HBFS-STARTSTOP-REMOTE-AAA

This is the variant where three smaller AAA batteries are used. This option 
delivers enough voltage for the everything to function properly even when 
batteries discharged to 1V each. This is the option that is most in tune 
with the original remote. No Type-C or direct re-charging unfortunately.

## Li-Ion and Li-Polymer Charging

The charging chip used is the TI's **BQ25170DSGR** featuring low quiescent 
current and up to 800mA of charging current. The current settings have to 
be sized for the appropriate cell used. Adjust R9 appropriately.

## Keycaps and RGB LEDs

**Kailh PG1316S** keycaps are compatible with the Cherry MX ULP switches, 
as found out by [PR#13](https://github.com/pashutk/Cherry_MX_ULP/issues/13) 
in the Cherry MX ULP repository. Thanks to the custom keyboard community 
there are several ways to [source keycaps](https://github.com/pashutk/Cherry_MX_ULP#keycaps). 
The recommended clear keycaps will allow users to observe the mechanical 
intricacy of the switch itself.

The **MX6C-K3NB** low profile keyboard switch is commonly used with the 
SK6805-E-J LEDs. Since these are not directly available through regular 
distributors and have various part numbers (such as SK6805-EC15 from 
Normandled), an ams OSRAM RGB un-addressable RGB LED can be used as the
more expensive alternative.

## Programming LED

The programming LED recommended is a thin 0.8mm plastic encased emitter 
from Inolux. This option should be impact resistant if the remote is to 
be carried in a toolbox. If not available to easily source, the more 
common Vishay P/N VSMY2943SL with a narrower FoV can be used instead.

## Contributions

HBFS Robotics contributes in the robotics space by dedicating its work to 
the **public domain**. We find ways.
