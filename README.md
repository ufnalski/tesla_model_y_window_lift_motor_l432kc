# Tesla Model Y (2022) window lift motor [STM32L432KC]
The part number is [G03482-10x](https://allegro.pl/listing?string=g03482) by [Brose](https://www.brose.com/us-en/products/technology-for-vehicle-doors-and-liftgates/).

![Tesla Model Y window lift motor in action](/Assets/Images/tesla_window_lift_motor_in_action.jpg)

# Missing files?
Don't worry :slightly_smiling_face: Just log in to MyST and hit Alt-K to generate /Drivers/CMCIS/ and /Drivers/STM32L4xx_HAL_Driver/ based on the .ioc file. After a couple of seconds your project will be ready for building.

> [!IMPORTANT]
> I was unable to identify the Hall effect IC used (marking 3021 on SOT-23-3). There is also a BVW18 (an 18 V Zener diode?). There are only two pins assigned to sensing circuitry. Playing with it indicates that the IC operates as a current source. It must be then something similar to [TMAG5124](https://www.ti.com/lit/ds/symlink/tmag5124.pdf). I ended up with 220R and 5 V (3.3 V was too low to make the IC alive), that gave me two voltage levels: ca. 1.5 V and ca. 3.0 V. The sensing circuitry on my side is then completed with a rail-to-rail input/output [opamp](https://www.microchip.com/en-us/product/mcp6002) to produce CMOS logic levels.

![Tesla Model Y window lift motor Hall effect sensor](/Assets/Images/scope_opamp_comparator.jpg)

> [!NOTE]
> It is necessary to have two shifted channels to be able to detect rotation direction. However, in some low-performance drives it is sufficient to assume that the rotation direction is consistent with the armature voltage polarity. This is especially apparent in drives in which an external load torque has next to no ability to turn the motor, e.g. due to almost self-locking high-ratio warm gear (as the one in our DUT[^1]), and in which moment of inertia is relatively low (as for our DUT). And by low-performance drives I mean drives that are not expected to actuate some precision machinery over some challenging reference trajectories. This does not mean that such a drive cannot be at the same time a high-quality, reliable and durable product. It may even happen that a drive is equipped with a quadrature encoder but only one channel is used due to no free GPIOs left on a microcontroller side, e.g. [ELEGOO Tumbller Self-Balancing Robot Car](https://www.elegoo.com/blogs/arduino-projects/elegoo-tumbller-self-balancing-robot-car-tutorial).

[^1]: [Device under test](https://en.wikipedia.org/wiki/Device_under_test) (Wikipedia)

# Service information, incl. wiring diagrams
There is an official service portal that even don't ask for your email. Shout-out/kudos to Tesla, Inc. :grey_exclamation:
* [Tesla Service Portal](https://service.tesla.com/en-US/) (Tesla, Inc.)
* [Tesla Model Y Service Information](https://service.tesla.com/en-US/vehicle-models/ModelY) (Tesla, Inc.)
* [Tesla Model Y Electrical Reference](https://service.tesla.com/docs/ModelY/ElectricalReference/) (Tesla, Inc.)

![Tesla Model Y window lift motor wiring](/Assets/Images/tesla_window_lift_motor_wiring.JPG)

# Call to action
Create your own [home laboratory/workshop/garage](http://ufnalski.edu.pl/control_engineering_for_hobbyists/2025_dzien_popularyzacji_matematyki/Dzien_Popularyzacji_Matematyki_2025.pdf)! Get inspired by [ControllersTech](https://www.youtube.com/@ControllersTech), [DroneBot Workshop](https://www.youtube.com/@Dronebotworkshop), [Andreas Spiess](https://www.youtube.com/@AndreasSpiess), [GreatScott!](https://www.youtube.com/@greatscottlab), [bitluni's lab](https://www.youtube.com/@bitluni), [ElectroBOOM](https://www.youtube.com/@ElectroBOOM), [Phil's Lab](https://www.youtube.com/@PhilsLab), [atomic14](https://www.youtube.com/@atomic14), [That Project](https://www.youtube.com/@ThatProject), [Paul McWhorter](https://www.youtube.com/@paulmcwhorter), [Max Imagination](https://www.youtube.com/@MaxImagination), [Nikodem Bartnik](https://www.youtube.com/@nikodembartnik), [Stuff Made Here](https://www.youtube.com/@StuffMadeHere), [Mario's Ideas](https://www.youtube.com/@marios_ideas), [Aaed Musa](https://www.aaedmusa.com/), and many other professional hobbyists sharing their awesome projects and tutorials! Shout-out/kudos to all of them! Promote [README-driven learning](http://ufnalski.edu.pl/proceedings/sene2025/Ufnalski_PE_formatted_SENE_2025.pdf) :slightly_smiling_face:

> [!WARNING]
> Electric drives and Hall effect sensors - do try them at home :exclamation:

210+ challenges to start from: [Control Engineering for Hobbyists at the Warsaw University of Technology](http://ufnalski.edu.pl/control_engineering_for_hobbyists/Control_Engineering_for_Hobbyists_list_of_challenges.pdf).

Initial commit date: :two::seven:.:one::two:.:two::zero::two::five:. To my gorgeous :two::two:-year-old wife, thank you for sharing your life with me :grey_exclamation:
