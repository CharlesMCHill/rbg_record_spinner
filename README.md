# rbg_record_spinner
A wall-mounted display that rotates a vinyl record using an SG90 servo. An nRF5340 DK receives Bluetooth Low Energy commands that start and stop the movement. The firmware is written in C on Zephyr with the nRF Connect SDK, using a custom devicetree configuration and PWM to control the servo. The chassis and mounting hardware are custom 3D-printed parts.
