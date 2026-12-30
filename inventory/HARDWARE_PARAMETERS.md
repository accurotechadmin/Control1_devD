# Hardware parameter candidates

Candidate diagnostic and configuration fields, grouped by hardware target. Every entry is a research question: confirm provider, units, range, access mode, update cadence, calibration, and safe test. An advanced parameter is not necessarily readable or writable. Values must distinguish unsupported, unavailable, stale and unknown. No current sensor reading or firmware API is implied.

## Main application SoC

- **PAR-001 — Model:** Basic diagnostic view; establish safe observation semantics for HW-001.
- **PAR-002 — Cores:** Basic diagnostic view; establish safe observation semantics for HW-001.
- **PAR-003 — Clock (MHz):** Basic diagnostic view; establish safe observation semantics for HW-001.
- **PAR-004 — Temperature (C):** Advanced diagnostic view; establish safe observation semantics for HW-001.
- **PAR-005 — Reset reason:** Advanced diagnostic view; establish safe observation semantics for HW-001.
- **PAR-006 — Clock policy:** Advanced diagnostic view; establish safe observation semantics for HW-001.
- **PAR-007 — Chip revision:** Additional diagnostic view; establish safe observation semantics for HW-001.
- **PAR-008 — Minimum free heap (bytes):** Additional diagnostic view; establish safe observation semantics for HW-001.

## Internal working RAM

- **PAR-009 — Total capacity (bytes):** Basic diagnostic view; establish safe observation semantics for HW-005.
- **PAR-010 — Available capacity (bytes):** Basic diagnostic view; establish safe observation semantics for HW-005.
- **PAR-011 — Largest free block (bytes):** Basic diagnostic view; establish safe observation semantics for HW-005.
- **PAR-012 — Allocation failures:** Advanced diagnostic view; establish safe observation semantics for HW-005.
- **PAR-013 — Memory type:** Advanced diagnostic view; establish safe observation semantics for HW-005.
- **PAR-014 — Memory test:** Advanced diagnostic view; establish safe observation semantics for HW-005.
- **PAR-015 — Minimum free heap (bytes):** Additional diagnostic view; establish safe observation semantics for HW-005.
- **PAR-016 — Tested region size (bytes):** Additional diagnostic view; establish safe observation semantics for HW-005.

## External PSRAM

- **PAR-017 — Total capacity (bytes):** Basic diagnostic view; establish safe observation semantics for HW-006.
- **PAR-018 — Available capacity (bytes):** Basic diagnostic view; establish safe observation semantics for HW-006.
- **PAR-019 — Largest free block (bytes):** Basic diagnostic view; establish safe observation semantics for HW-006.
- **PAR-020 — Allocation failures:** Advanced diagnostic view; establish safe observation semantics for HW-006.
- **PAR-021 — Memory type:** Advanced diagnostic view; establish safe observation semantics for HW-006.
- **PAR-022 — Memory test:** Advanced diagnostic view; establish safe observation semantics for HW-006.
- **PAR-023 — Minimum free heap (bytes):** Additional diagnostic view; establish safe observation semantics for HW-006.
- **PAR-024 — Tested region size (bytes):** Additional diagnostic view; establish safe observation semantics for HW-006.

## Program flash

- **PAR-025 — Capacity (bytes):** Basic diagnostic view; establish safe observation semantics for HW-007.
- **PAR-026 — Firmware version:** Basic diagnostic view; establish safe observation semantics for HW-007.
- **PAR-027 — Partition layout:** Basic diagnostic view; establish safe observation semantics for HW-007.
- **PAR-028 — Chip identity:** Advanced diagnostic view; establish safe observation semantics for HW-007.
- **PAR-029 — Wear indicators:** Advanced diagnostic view; establish safe observation semantics for HW-007.
- **PAR-030 — Read-only integrity:** Advanced diagnostic view; establish safe observation semantics for HW-007.
- **PAR-031 — Readable region:** Additional diagnostic view; establish safe observation semantics for HW-007.
- **PAR-032 — Integrity result:** Additional diagnostic view; establish safe observation semantics for HW-007.

## LCD panel

- **PAR-033 — Resolution (px):** Basic diagnostic view; establish safe observation semantics for HW-015.
- **PAR-034 — Orientation:** Basic diagnostic view; establish safe observation semantics for HW-015.
- **PAR-035 — Refresh rate (Hz):** Basic diagnostic view; establish safe observation semantics for HW-015.
- **PAR-036 — Pixel format:** Advanced diagnostic view; establish safe observation semantics for HW-015.
- **PAR-037 — Panel identity:** Advanced diagnostic view; establish safe observation semantics for HW-015.
- **PAR-038 — Color pattern:** Advanced diagnostic view; establish safe observation semantics for HW-015.
- **PAR-039 — Grid pattern:** Additional diagnostic view; establish safe observation semantics for HW-015.
- **PAR-040 — Defect observation:** Additional diagnostic view; establish safe observation semantics for HW-015.

## Display controller ST7121

- **PAR-041 — Resolution (px):** Basic diagnostic view; establish safe observation semantics for HW-016.
- **PAR-042 — Orientation:** Basic diagnostic view; establish safe observation semantics for HW-016.
- **PAR-043 — Refresh rate (Hz):** Basic diagnostic view; establish safe observation semantics for HW-016.
- **PAR-044 — Pixel format:** Advanced diagnostic view; establish safe observation semantics for HW-016.
- **PAR-045 — Panel identity:** Advanced diagnostic view; establish safe observation semantics for HW-016.
- **PAR-046 — Color pattern:** Advanced diagnostic view; establish safe observation semantics for HW-016.
- **PAR-047 — Grid pattern:** Additional diagnostic view; establish safe observation semantics for HW-016.
- **PAR-048 — Defect observation:** Additional diagnostic view; establish safe observation semantics for HW-016.

## LCD backlight

- **PAR-049 — Brightness (%):** Basic diagnostic view; establish safe observation semantics for HW-022.
- **PAR-050 — Backlight state:** Basic diagnostic view; establish safe observation semantics for HW-022.
- **PAR-051 — Brightness range (%):** Basic diagnostic view; establish safe observation semantics for HW-022.
- **PAR-052 — PWM frequency (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-022.
- **PAR-053 — Restore state:** Advanced diagnostic view; establish safe observation semantics for HW-022.
- **PAR-054 — Brightness control:** Advanced diagnostic view; establish safe observation semantics for HW-022.

## Display flex connector

- **PAR-055 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-024.
- **PAR-056 — Visual condition:** Basic diagnostic view; establish safe observation semantics for HW-024.
- **PAR-057 — Connector type:** Basic diagnostic view; establish safe observation semantics for HW-024.
- **PAR-058 — Signal mapping:** Advanced diagnostic view; establish safe observation semantics for HW-024.
- **PAR-059 — Seating evidence:** Advanced diagnostic view; establish safe observation semantics for HW-024.
- **PAR-060 — Inspection notes:** Advanced diagnostic view; establish safe observation semantics for HW-024.

## Touch controller ST7121

- **PAR-061 — Touch position (px):** Basic diagnostic view; establish safe observation semantics for HW-025.
- **PAR-062 — Contact state:** Basic diagnostic view; establish safe observation semantics for HW-025.
- **PAR-063 — Contact count:** Basic diagnostic view; establish safe observation semantics for HW-025.
- **PAR-064 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-025.
- **PAR-065 — Sampling rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-025.
- **PAR-066 — Touch sampling:** Advanced diagnostic view; establish safe observation semantics for HW-025.
- **PAR-067 — Multi-touch contacts:** Additional diagnostic view; establish safe observation semantics for HW-025.
- **PAR-068 — Edge coverage:** Additional diagnostic view; establish safe observation semantics for HW-025.
- **PAR-069 — Controller identification:** Additional diagnostic view; establish safe observation semantics for HW-025.

## Camera imaging sensor

- **PAR-070 — Preview state:** Basic diagnostic view; establish safe observation semantics for HW-030.
- **PAR-071 — Frame size (px):** Basic diagnostic view; establish safe observation semantics for HW-030.
- **PAR-072 — Frame rate (fps):** Basic diagnostic view; establish safe observation semantics for HW-030.
- **PAR-073 — Exposure:** Advanced diagnostic view; establish safe observation semantics for HW-030.
- **PAR-074 — Gain:** Advanced diagnostic view; establish safe observation semantics for HW-030.
- **PAR-075 — Sensor identity:** Advanced diagnostic view; establish safe observation semantics for HW-030.
- **PAR-076 — Sensor format:** Additional diagnostic view; establish safe observation semantics for HW-030.
- **PAR-077 — Temporary capture:** Additional diagnostic view; establish safe observation semantics for HW-030.

## Camera optics

- **PAR-078 — Focus observation:** Basic diagnostic view; establish safe observation semantics for HW-031.
- **PAR-079 — Image clarity:** Basic diagnostic view; establish safe observation semantics for HW-031.
- **PAR-080 — Field of view:** Basic diagnostic view; establish safe observation semantics for HW-031.
- **PAR-081 — Focus method:** Advanced diagnostic view; establish safe observation semantics for HW-031.
- **PAR-082 — Lens condition:** Advanced diagnostic view; establish safe observation semantics for HW-031.
- **PAR-083 — Visual inspection:** Advanced diagnostic view; establish safe observation semantics for HW-031.

## Camera power rails

- **PAR-084 — Supply state:** Basic diagnostic view; establish safe observation semantics for HW-038.
- **PAR-085 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-038.
- **PAR-086 — Supply source:** Basic diagnostic view; establish safe observation semantics for HW-038.
- **PAR-087 — Power sequence:** Advanced diagnostic view; establish safe observation semantics for HW-038.
- **PAR-088 — Current (mA):** Advanced diagnostic view; establish safe observation semantics for HW-038.
- **PAR-089 — Rail dependency:** Advanced diagnostic view; establish safe observation semantics for HW-038.

## Microphone 1

- **PAR-090 — Capture state:** Basic diagnostic view; establish safe observation semantics for HW-039.
- **PAR-091 — Input level:** Basic diagnostic view; establish safe observation semantics for HW-039.
- **PAR-092 — Selected input:** Basic diagnostic view; establish safe observation semantics for HW-039.
- **PAR-093 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-039.
- **PAR-094 — Channel:** Advanced diagnostic view; establish safe observation semantics for HW-039.
- **PAR-095 — Capture consent:** Advanced diagnostic view; establish safe observation semantics for HW-039.
- **PAR-096 — Channel mapping:** Additional diagnostic view; establish safe observation semantics for HW-039.
- **PAR-097 — Temporary sample:** Additional diagnostic view; establish safe observation semantics for HW-039.

## Microphone 2

- **PAR-098 — Capture state:** Basic diagnostic view; establish safe observation semantics for HW-040.
- **PAR-099 — Input level:** Basic diagnostic view; establish safe observation semantics for HW-040.
- **PAR-100 — Selected input:** Basic diagnostic view; establish safe observation semantics for HW-040.
- **PAR-101 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-040.
- **PAR-102 — Channel:** Advanced diagnostic view; establish safe observation semantics for HW-040.
- **PAR-103 — Capture consent:** Advanced diagnostic view; establish safe observation semantics for HW-040.
- **PAR-104 — Channel mapping:** Additional diagnostic view; establish safe observation semantics for HW-040.
- **PAR-105 — Temporary sample:** Additional diagnostic view; establish safe observation semantics for HW-040.

## Microphone front end

- **PAR-106 — Input route:** Basic diagnostic view; establish safe observation semantics for HW-041.
- **PAR-107 — Signal level:** Basic diagnostic view; establish safe observation semantics for HW-041.
- **PAR-108 — Gain (dB):** Basic diagnostic view; establish safe observation semantics for HW-041.
- **PAR-109 — Sample format:** Advanced diagnostic view; establish safe observation semantics for HW-041.
- **PAR-110 — Noise observation:** Advanced diagnostic view; establish safe observation semantics for HW-041.
- **PAR-111 — Route availability:** Advanced diagnostic view; establish safe observation semantics for HW-041.

## Audio playback codec

- **PAR-112 — Output route:** Basic diagnostic view; establish safe observation semantics for HW-042.
- **PAR-113 — Volume (%):** Basic diagnostic view; establish safe observation semantics for HW-042.
- **PAR-114 — Sample rate (Hz):** Basic diagnostic view; establish safe observation semantics for HW-042.
- **PAR-115 — Sample format:** Advanced diagnostic view; establish safe observation semantics for HW-042.
- **PAR-116 — Codec identity:** Advanced diagnostic view; establish safe observation semantics for HW-042.
- **PAR-117 — Playback state:** Advanced diagnostic view; establish safe observation semantics for HW-042.

## Speaker amplifier

- **PAR-118 — Amplifier state:** Basic diagnostic view; establish safe observation semantics for HW-048.
- **PAR-119 — Output level:** Basic diagnostic view; establish safe observation semantics for HW-048.
- **PAR-120 — Gain (dB):** Basic diagnostic view; establish safe observation semantics for HW-048.
- **PAR-121 — Supply state:** Advanced diagnostic view; establish safe observation semantics for HW-048.
- **PAR-122 — Output route:** Advanced diagnostic view; establish safe observation semantics for HW-048.
- **PAR-123 — Thermal status:** Advanced diagnostic view; establish safe observation semantics for HW-048.

## Speaker transducer

- **PAR-124 — Playback state:** Basic diagnostic view; establish safe observation semantics for HW-049.
- **PAR-125 — Volume (%):** Basic diagnostic view; establish safe observation semantics for HW-049.
- **PAR-126 — Audible observation:** Basic diagnostic view; establish safe observation semantics for HW-049.
- **PAR-127 — Test tone frequency (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-049.
- **PAR-128 — Output route:** Advanced diagnostic view; establish safe observation semantics for HW-049.
- **PAR-129 — Speaker inspection:** Advanced diagnostic view; establish safe observation semantics for HW-049.

## Headphone output left

- **PAR-130 — Output state:** Basic diagnostic view; establish safe observation semantics for HW-050.
- **PAR-131 — Volume (%):** Basic diagnostic view; establish safe observation semantics for HW-050.
- **PAR-132 — Channel:** Basic diagnostic view; establish safe observation semantics for HW-050.
- **PAR-133 — Test tone frequency (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-050.
- **PAR-134 — Route:** Advanced diagnostic view; establish safe observation semantics for HW-050.
- **PAR-135 — Audible observation:** Advanced diagnostic view; establish safe observation semantics for HW-050.

## Headphone output right

- **PAR-136 — Output state:** Basic diagnostic view; establish safe observation semantics for HW-051.
- **PAR-137 — Volume (%):** Basic diagnostic view; establish safe observation semantics for HW-051.
- **PAR-138 — Channel:** Basic diagnostic view; establish safe observation semantics for HW-051.
- **PAR-139 — Test tone frequency (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-051.
- **PAR-140 — Route:** Advanced diagnostic view; establish safe observation semantics for HW-051.
- **PAR-141 — Audible observation:** Advanced diagnostic view; establish safe observation semantics for HW-051.

## Headphone plug detect

- **PAR-142 — Plug state:** Basic diagnostic view; establish safe observation semantics for HW-052.
- **PAR-143 — Detection availability:** Basic diagnostic view; establish safe observation semantics for HW-052.
- **PAR-144 — Last change:** Basic diagnostic view; establish safe observation semantics for HW-052.
- **PAR-145 — Detection polarity:** Advanced diagnostic view; establish safe observation semantics for HW-052.
- **PAR-146 — Debounce:** Advanced diagnostic view; establish safe observation semantics for HW-052.
- **PAR-147 — Source evidence:** Advanced diagnostic view; establish safe observation semantics for HW-052.

## Headset microphone input

- **PAR-148 — Capture state:** Basic diagnostic view; establish safe observation semantics for HW-053.
- **PAR-149 — Input level:** Basic diagnostic view; establish safe observation semantics for HW-053.
- **PAR-150 — Selected input:** Basic diagnostic view; establish safe observation semantics for HW-053.
- **PAR-151 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-053.
- **PAR-152 — Channel:** Advanced diagnostic view; establish safe observation semantics for HW-053.
- **PAR-153 — Capture consent:** Advanced diagnostic view; establish safe observation semantics for HW-053.
- **PAR-154 — Channel mapping:** Additional diagnostic view; establish safe observation semantics for HW-053.
- **PAR-155 — Temporary sample:** Additional diagnostic view; establish safe observation semantics for HW-053.

## Audio analog power and ground

- **PAR-156 — Supply state:** Basic diagnostic view; establish safe observation semantics for HW-054.
- **PAR-157 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-054.
- **PAR-158 — Ground reference:** Basic diagnostic view; establish safe observation semantics for HW-054.
- **PAR-159 — Noise observation:** Advanced diagnostic view; establish safe observation semantics for HW-054.
- **PAR-160 — Supply dependencies:** Advanced diagnostic view; establish safe observation semantics for HW-054.
- **PAR-161 — Measurement method:** Advanced diagnostic view; establish safe observation semantics for HW-054.

## Accelerometer X

- **PAR-162 — Acceleration (m/s2):** Basic diagnostic view; establish safe observation semantics for HW-055.
- **PAR-163 — Axis:** Basic diagnostic view; establish safe observation semantics for HW-055.
- **PAR-164 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-055.
- **PAR-165 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-055.
- **PAR-166 — Range (g):** Advanced diagnostic view; establish safe observation semantics for HW-055.
- **PAR-167 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-055.
- **PAR-168 — Axis orientation:** Additional diagnostic view; establish safe observation semantics for HW-055.
- **PAR-169 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-055.

## Accelerometer Y

- **PAR-170 — Acceleration (m/s2):** Basic diagnostic view; establish safe observation semantics for HW-056.
- **PAR-171 — Axis:** Basic diagnostic view; establish safe observation semantics for HW-056.
- **PAR-172 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-056.
- **PAR-173 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-056.
- **PAR-174 — Range (g):** Advanced diagnostic view; establish safe observation semantics for HW-056.
- **PAR-175 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-056.
- **PAR-176 — Axis orientation:** Additional diagnostic view; establish safe observation semantics for HW-056.
- **PAR-177 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-056.

## Accelerometer Z

- **PAR-178 — Acceleration (m/s2):** Basic diagnostic view; establish safe observation semantics for HW-057.
- **PAR-179 — Axis:** Basic diagnostic view; establish safe observation semantics for HW-057.
- **PAR-180 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-057.
- **PAR-181 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-057.
- **PAR-182 — Range (g):** Advanced diagnostic view; establish safe observation semantics for HW-057.
- **PAR-183 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-057.
- **PAR-184 — Axis orientation:** Additional diagnostic view; establish safe observation semantics for HW-057.
- **PAR-185 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-057.

## Gyroscope X

- **PAR-186 — Angular velocity (deg/s):** Basic diagnostic view; establish safe observation semantics for HW-058.
- **PAR-187 — Axis:** Basic diagnostic view; establish safe observation semantics for HW-058.
- **PAR-188 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-058.
- **PAR-189 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-058.
- **PAR-190 — Range (deg/s):** Advanced diagnostic view; establish safe observation semantics for HW-058.
- **PAR-191 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-058.
- **PAR-192 — Axis orientation:** Additional diagnostic view; establish safe observation semantics for HW-058.
- **PAR-193 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-058.

## Gyroscope Y

- **PAR-194 — Angular velocity (deg/s):** Basic diagnostic view; establish safe observation semantics for HW-059.
- **PAR-195 — Axis:** Basic diagnostic view; establish safe observation semantics for HW-059.
- **PAR-196 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-059.
- **PAR-197 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-059.
- **PAR-198 — Range (deg/s):** Advanced diagnostic view; establish safe observation semantics for HW-059.
- **PAR-199 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-059.
- **PAR-200 — Axis orientation:** Additional diagnostic view; establish safe observation semantics for HW-059.
- **PAR-201 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-059.

## Gyroscope Z

- **PAR-202 — Angular velocity (deg/s):** Basic diagnostic view; establish safe observation semantics for HW-060.
- **PAR-203 — Axis:** Basic diagnostic view; establish safe observation semantics for HW-060.
- **PAR-204 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-060.
- **PAR-205 — Sample rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-060.
- **PAR-206 — Range (deg/s):** Advanced diagnostic view; establish safe observation semantics for HW-060.
- **PAR-207 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-060.
- **PAR-208 — Axis orientation:** Additional diagnostic view; establish safe observation semantics for HW-060.
- **PAR-209 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-060.

## IMU interrupt

- **PAR-210 — Interrupt state:** Basic diagnostic view; establish safe observation semantics for HW-061.
- **PAR-211 — Last event:** Basic diagnostic view; establish safe observation semantics for HW-061.
- **PAR-212 — Event count:** Basic diagnostic view; establish safe observation semantics for HW-061.
- **PAR-213 — Trigger condition:** Advanced diagnostic view; establish safe observation semantics for HW-061.
- **PAR-214 — Routing:** Advanced diagnostic view; establish safe observation semantics for HW-061.
- **PAR-215 — Wake capability:** Advanced diagnostic view; establish safe observation semantics for HW-061.

## RTC clock

- **PAR-216 — Date and time:** Basic diagnostic view; establish safe observation semantics for HW-064.
- **PAR-217 — Time source:** Basic diagnostic view; establish safe observation semantics for HW-064.
- **PAR-218 — Time quality:** Basic diagnostic view; establish safe observation semantics for HW-064.
- **PAR-219 — Clock drift:** Advanced diagnostic view; establish safe observation semantics for HW-064.
- **PAR-220 — Time zone:** Advanced diagnostic view; establish safe observation semantics for HW-064.
- **PAR-221 — Set time:** Advanced diagnostic view; establish safe observation semantics for HW-064.
- **PAR-222 — Clock validity:** Additional diagnostic view; establish safe observation semantics for HW-064.
- **PAR-223 — Reference comparison:** Additional diagnostic view; establish safe observation semantics for HW-064.

## RTC alarm output

- **PAR-224 — Alarm state:** Basic diagnostic view; establish safe observation semantics for HW-065.
- **PAR-225 — Scheduled time:** Basic diagnostic view; establish safe observation semantics for HW-065.
- **PAR-226 — Last event:** Basic diagnostic view; establish safe observation semantics for HW-065.
- **PAR-227 — Alarm source:** Advanced diagnostic view; establish safe observation semantics for HW-065.
- **PAR-228 — Wake routing:** Advanced diagnostic view; establish safe observation semantics for HW-065.
- **PAR-229 — Alarm configuration:** Advanced diagnostic view; establish safe observation semantics for HW-065.
- **PAR-230 — Alarm event:** Additional diagnostic view; establish safe observation semantics for HW-065.
- **PAR-231 — Wake test:** Additional diagnostic view; establish safe observation semantics for HW-065.

## RTC backup capacitor

- **PAR-232 — Backup state:** Basic diagnostic view; establish safe observation semantics for HW-066.
- **PAR-233 — Retention observation:** Basic diagnostic view; establish safe observation semantics for HW-066.
- **PAR-234 — Backup source:** Basic diagnostic view; establish safe observation semantics for HW-066.
- **PAR-235 — Voltage (V):** Advanced diagnostic view; establish safe observation semantics for HW-066.
- **PAR-236 — Retention duration:** Advanced diagnostic view; establish safe observation semantics for HW-066.
- **PAR-237 — Test prerequisites:** Advanced diagnostic view; establish safe observation semantics for HW-066.

## RTC backup circuit

- **PAR-238 — Backup state:** Basic diagnostic view; establish safe observation semantics for HW-067.
- **PAR-239 — Retention observation:** Basic diagnostic view; establish safe observation semantics for HW-067.
- **PAR-240 — Backup source:** Basic diagnostic view; establish safe observation semantics for HW-067.
- **PAR-241 — Voltage (V):** Advanced diagnostic view; establish safe observation semantics for HW-067.
- **PAR-242 — Retention duration:** Advanced diagnostic view; establish safe observation semantics for HW-067.
- **PAR-243 — Test prerequisites:** Advanced diagnostic view; establish safe observation semantics for HW-067.

## Battery pack

- **PAR-244 — Battery present:** Basic diagnostic view; establish safe observation semantics for HW-069.
- **PAR-245 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-069.
- **PAR-246 — Current (mA):** Basic diagnostic view; establish safe observation semantics for HW-069.
- **PAR-247 — Charge state:** Advanced diagnostic view; establish safe observation semantics for HW-069.
- **PAR-248 — Model:** Advanced diagnostic view; establish safe observation semantics for HW-069.
- **PAR-249 — Capacity (mAh):** Advanced diagnostic view; establish safe observation semantics for HW-069.
- **PAR-250 — Battery model:** Additional diagnostic view; establish safe observation semantics for HW-069.
- **PAR-251 — Power source:** Additional diagnostic view; establish safe observation semantics for HW-069.

## Battery contacts

- **PAR-252 — Contact condition:** Basic diagnostic view; establish safe observation semantics for HW-070.
- **PAR-253 — Connection observation:** Basic diagnostic view; establish safe observation semantics for HW-070.
- **PAR-254 — Contact material:** Basic diagnostic view; establish safe observation semantics for HW-070.
- **PAR-255 — Voltage (V):** Advanced diagnostic view; establish safe observation semantics for HW-070.
- **PAR-256 — Connector identity:** Advanced diagnostic view; establish safe observation semantics for HW-070.
- **PAR-257 — Inspection notes:** Advanced diagnostic view; establish safe observation semantics for HW-070.

## Battery voltage monitor

- **PAR-258 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-071.
- **PAR-259 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-071.
- **PAR-260 — Measurement range (V):** Basic diagnostic view; establish safe observation semantics for HW-071.
- **PAR-261 — Resolution (V):** Advanced diagnostic view; establish safe observation semantics for HW-071.
- **PAR-262 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-071.
- **PAR-263 — Monitor identity:** Advanced diagnostic view; establish safe observation semantics for HW-071.
- **PAR-264 — Measurement point:** Additional diagnostic view; establish safe observation semantics for HW-071.
- **PAR-265 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-071.

## Battery current monitor

- **PAR-266 — Current (mA):** Basic diagnostic view; establish safe observation semantics for HW-072.
- **PAR-267 — Direction:** Basic diagnostic view; establish safe observation semantics for HW-072.
- **PAR-268 — Sample time:** Basic diagnostic view; establish safe observation semantics for HW-072.
- **PAR-269 — Measurement range (mA):** Advanced diagnostic view; establish safe observation semantics for HW-072.
- **PAR-270 — Calibration:** Advanced diagnostic view; establish safe observation semantics for HW-072.
- **PAR-271 — Monitor identity:** Advanced diagnostic view; establish safe observation semantics for HW-072.
- **PAR-272 — Sign convention:** Additional diagnostic view; establish safe observation semantics for HW-072.
- **PAR-273 — Data freshness:** Additional diagnostic view; establish safe observation semantics for HW-072.

## Battery shunt resistor

- **PAR-274 — Resistance (ohm):** Basic diagnostic view; establish safe observation semantics for HW-073.
- **PAR-275 — Voltage drop (mV):** Basic diagnostic view; establish safe observation semantics for HW-073.
- **PAR-276 — Current (mA):** Basic diagnostic view; establish safe observation semantics for HW-073.
- **PAR-277 — Tolerance:** Advanced diagnostic view; establish safe observation semantics for HW-073.
- **PAR-278 — Power rating (W):** Advanced diagnostic view; establish safe observation semantics for HW-073.
- **PAR-279 — Measurement method:** Advanced diagnostic view; establish safe observation semantics for HW-073.

## Charging controller

- **PAR-280 — Charging state:** Basic diagnostic view; establish safe observation semantics for HW-074.
- **PAR-281 — Input state:** Basic diagnostic view; establish safe observation semantics for HW-074.
- **PAR-282 — Fault state:** Basic diagnostic view; establish safe observation semantics for HW-074.
- **PAR-283 — Charge current (mA):** Advanced diagnostic view; establish safe observation semantics for HW-074.
- **PAR-284 — Charge voltage (V):** Advanced diagnostic view; establish safe observation semantics for HW-074.
- **PAR-285 — Controller identity:** Advanced diagnostic view; establish safe observation semantics for HW-074.

## Buck-boost power converter

- **PAR-286 — Output state:** Basic diagnostic view; establish safe observation semantics for HW-078.
- **PAR-287 — Input voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-078.
- **PAR-288 — Output voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-078.
- **PAR-289 — Operating mode:** Advanced diagnostic view; establish safe observation semantics for HW-078.
- **PAR-290 — Current (mA):** Advanced diagnostic view; establish safe observation semantics for HW-078.
- **PAR-291 — Converter identity:** Advanced diagnostic view; establish safe observation semantics for HW-078.

## USB input power path

- **PAR-292 — Input present:** Basic diagnostic view; establish safe observation semantics for HW-079.
- **PAR-293 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-079.
- **PAR-294 — Source:** Basic diagnostic view; establish safe observation semantics for HW-079.
- **PAR-295 — Current (mA):** Advanced diagnostic view; establish safe observation semantics for HW-079.
- **PAR-296 — Input limits:** Advanced diagnostic view; establish safe observation semantics for HW-079.
- **PAR-297 — Path state:** Advanced diagnostic view; establish safe observation semantics for HW-079.

## External power input path

- **PAR-298 — Input present:** Basic diagnostic view; establish safe observation semantics for HW-080.
- **PAR-299 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-080.
- **PAR-300 — Source:** Basic diagnostic view; establish safe observation semantics for HW-080.
- **PAR-301 — Current (mA):** Advanced diagnostic view; establish safe observation semantics for HW-080.
- **PAR-302 — Input limits:** Advanced diagnostic view; establish safe observation semantics for HW-080.
- **PAR-303 — Path state:** Advanced diagnostic view; establish safe observation semantics for HW-080.

## System 3.3 V supply

- **PAR-304 — Rail state:** Basic diagnostic view; establish safe observation semantics for HW-081.
- **PAR-305 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-081.
- **PAR-306 — Load current (mA):** Basic diagnostic view; establish safe observation semantics for HW-081.
- **PAR-307 — Enable source:** Advanced diagnostic view; establish safe observation semantics for HW-081.
- **PAR-308 — Rail limits:** Advanced diagnostic view; establish safe observation semantics for HW-081.
- **PAR-309 — Power dependencies:** Advanced diagnostic view; establish safe observation semantics for HW-081.

## Internal 5 V rail

- **PAR-310 — Rail state:** Basic diagnostic view; establish safe observation semantics for HW-082.
- **PAR-311 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-082.
- **PAR-312 — Load current (mA):** Basic diagnostic view; establish safe observation semantics for HW-082.
- **PAR-313 — Enable source:** Advanced diagnostic view; establish safe observation semantics for HW-082.
- **PAR-314 — Rail limits:** Advanced diagnostic view; establish safe observation semantics for HW-082.
- **PAR-315 — Power dependencies:** Advanced diagnostic view; establish safe observation semantics for HW-082.

## Expansion switched 5 V

- **PAR-316 — Rail state:** Basic diagnostic view; establish safe observation semantics for HW-083.
- **PAR-317 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-083.
- **PAR-318 — Load current (mA):** Basic diagnostic view; establish safe observation semantics for HW-083.
- **PAR-319 — Enable source:** Advanced diagnostic view; establish safe observation semantics for HW-083.
- **PAR-320 — Rail limits:** Advanced diagnostic view; establish safe observation semantics for HW-083.
- **PAR-321 — Power dependencies:** Advanced diagnostic view; establish safe observation semantics for HW-083.

## USB-A switched 5 V

- **PAR-322 — Rail state:** Basic diagnostic view; establish safe observation semantics for HW-084.
- **PAR-323 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-084.
- **PAR-324 — Load current (mA):** Basic diagnostic view; establish safe observation semantics for HW-084.
- **PAR-325 — Enable source:** Advanced diagnostic view; establish safe observation semantics for HW-084.
- **PAR-326 — Rail limits:** Advanced diagnostic view; establish safe observation semantics for HW-084.
- **PAR-327 — Power dependencies:** Advanced diagnostic view; establish safe observation semantics for HW-084.

## C6 switched power

- **PAR-328 — Rail state:** Basic diagnostic view; establish safe observation semantics for HW-085.
- **PAR-329 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-085.
- **PAR-330 — Load current (mA):** Basic diagnostic view; establish safe observation semantics for HW-085.
- **PAR-331 — Enable source:** Advanced diagnostic view; establish safe observation semantics for HW-085.
- **PAR-332 — Rail limits:** Advanced diagnostic view; establish safe observation semantics for HW-085.
- **PAR-333 — Power dependencies:** Advanced diagnostic view; establish safe observation semantics for HW-085.

## Power/wake controller

- **PAR-334 — Power state:** Basic diagnostic view; establish safe observation semantics for HW-087.
- **PAR-335 — Wake reason:** Basic diagnostic view; establish safe observation semantics for HW-087.
- **PAR-336 — Controller identity:** Basic diagnostic view; establish safe observation semantics for HW-087.
- **PAR-337 — Wake sources:** Advanced diagnostic view; establish safe observation semantics for HW-087.
- **PAR-338 — Shutdown policy:** Advanced diagnostic view; establish safe observation semantics for HW-087.
- **PAR-339 — Power dependencies:** Advanced diagnostic view; establish safe observation semantics for HW-087.

## Power button

- **PAR-340 — Button state:** Basic diagnostic view; establish safe observation semantics for HW-088.
- **PAR-341 — Press event:** Basic diagnostic view; establish safe observation semantics for HW-088.
- **PAR-342 — Last event:** Basic diagnostic view; establish safe observation semantics for HW-088.
- **PAR-343 — Hold duration (ms):** Advanced diagnostic view; establish safe observation semantics for HW-088.
- **PAR-344 — Wake role:** Advanced diagnostic view; establish safe observation semantics for HW-088.
- **PAR-345 — Debounce:** Advanced diagnostic view; establish safe observation semantics for HW-088.

## Internal status LED

- **PAR-346 — LED state:** Basic diagnostic view; establish safe observation semantics for HW-089.
- **PAR-347 — Color:** Basic diagnostic view; establish safe observation semantics for HW-089.
- **PAR-348 — Brightness (%):** Basic diagnostic view; establish safe observation semantics for HW-089.
- **PAR-349 — Pattern:** Advanced diagnostic view; establish safe observation semantics for HW-089.
- **PAR-350 — Control owner:** Advanced diagnostic view; establish safe observation semantics for HW-089.
- **PAR-351 — Restore state:** Advanced diagnostic view; establish safe observation semantics for HW-089.

## Wireless coprocessor

- **PAR-352 — Availability:** Basic diagnostic view; establish safe observation semantics for HW-090.
- **PAR-353 — Firmware version:** Basic diagnostic view; establish safe observation semantics for HW-090.
- **PAR-354 — Link state:** Basic diagnostic view; establish safe observation semantics for HW-090.
- **PAR-355 — Reset reason:** Advanced diagnostic view; establish safe observation semantics for HW-090.
- **PAR-356 — Interface state:** Advanced diagnostic view; establish safe observation semantics for HW-090.
- **PAR-357 — Supported roles:** Advanced diagnostic view; establish safe observation semantics for HW-090.
- **PAR-358 — Hosted link:** Additional diagnostic view; establish safe observation semantics for HW-090.
- **PAR-359 — Hosted protocol support:** Additional diagnostic view; establish safe observation semantics for HW-090.

## Wi-Fi receiver and transmitter

- **PAR-360 — Radio state:** Basic diagnostic view; establish safe observation semantics for HW-099.
- **PAR-361 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-099.
- **PAR-362 — Signal strength (dBm):** Basic diagnostic view; establish safe observation semantics for HW-099.
- **PAR-363 — Channel:** Advanced diagnostic view; establish safe observation semantics for HW-099.
- **PAR-364 — MAC address:** Advanced diagnostic view; establish safe observation semantics for HW-099.
- **PAR-365 — Network scan:** Advanced diagnostic view; establish safe observation semantics for HW-099.
- **PAR-366 — Known peer exchange:** Additional diagnostic view; establish safe observation semantics for HW-099.

## Bluetooth radio functions

- **PAR-367 — Radio state:** Basic diagnostic view; establish safe observation semantics for HW-100.
- **PAR-368 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-100.
- **PAR-369 — Signal strength (dBm):** Basic diagnostic view; establish safe observation semantics for HW-100.
- **PAR-370 — Supported roles:** Advanced diagnostic view; establish safe observation semantics for HW-100.
- **PAR-371 — Peer identity:** Advanced diagnostic view; establish safe observation semantics for HW-100.
- **PAR-372 — Discovery:** Advanced diagnostic view; establish safe observation semantics for HW-100.

## IEEE 802.15.4 radio

- **PAR-373 — Radio state:** Basic diagnostic view; establish safe observation semantics for HW-101.
- **PAR-374 — Supported roles:** Basic diagnostic view; establish safe observation semantics for HW-101.
- **PAR-375 — Channel:** Basic diagnostic view; establish safe observation semantics for HW-101.
- **PAR-376 — Link quality:** Advanced diagnostic view; establish safe observation semantics for HW-101.
- **PAR-377 — Network state:** Advanced diagnostic view; establish safe observation semantics for HW-101.
- **PAR-378 — Peer information:** Advanced diagnostic view; establish safe observation semantics for HW-101.

## Internal antenna

- **PAR-379 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-102.
- **PAR-380 — Antenna selection:** Basic diagnostic view; establish safe observation semantics for HW-102.
- **PAR-381 — Signal observation:** Basic diagnostic view; establish safe observation semantics for HW-102.
- **PAR-382 — Connector type:** Advanced diagnostic view; establish safe observation semantics for HW-102.
- **PAR-383 — Frequency range:** Advanced diagnostic view; establish safe observation semantics for HW-102.
- **PAR-384 — Inspection notes:** Advanced diagnostic view; establish safe observation semantics for HW-102.

## RF antenna switch

- **PAR-385 — Selected path:** Basic diagnostic view; establish safe observation semantics for HW-103.
- **PAR-386 — Switch state:** Basic diagnostic view; establish safe observation semantics for HW-103.
- **PAR-387 — Control owner:** Basic diagnostic view; establish safe observation semantics for HW-103.
- **PAR-388 — Supported paths:** Advanced diagnostic view; establish safe observation semantics for HW-103.
- **PAR-389 — Routing evidence:** Advanced diagnostic view; establish safe observation semantics for HW-103.
- **PAR-390 — Switch prerequisites:** Advanced diagnostic view; establish safe observation semantics for HW-103.

## External Wi-Fi antenna connector

- **PAR-391 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-104.
- **PAR-392 — Antenna selection:** Basic diagnostic view; establish safe observation semantics for HW-104.
- **PAR-393 — Signal observation:** Basic diagnostic view; establish safe observation semantics for HW-104.
- **PAR-394 — Connector type:** Advanced diagnostic view; establish safe observation semantics for HW-104.
- **PAR-395 — Frequency range:** Advanced diagnostic view; establish safe observation semantics for HW-104.
- **PAR-396 — Inspection notes:** Advanced diagnostic view; establish safe observation semantics for HW-104.

## Second external antenna connector

- **PAR-397 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-105.
- **PAR-398 — Antenna selection:** Basic diagnostic view; establish safe observation semantics for HW-105.
- **PAR-399 — Signal observation:** Basic diagnostic view; establish safe observation semantics for HW-105.
- **PAR-400 — Connector type:** Advanced diagnostic view; establish safe observation semantics for HW-105.
- **PAR-401 — Frequency range:** Advanced diagnostic view; establish safe observation semantics for HW-105.
- **PAR-402 — Inspection notes:** Advanced diagnostic view; establish safe observation semantics for HW-105.

## C6 programming service header

- **PAR-403 — Header identity:** Basic diagnostic view; establish safe observation semantics for HW-106.
- **PAR-404 — Physical condition:** Basic diagnostic view; establish safe observation semantics for HW-106.
- **PAR-405 — Pin mapping:** Basic diagnostic view; establish safe observation semantics for HW-106.
- **PAR-406 — Electrical limits:** Advanced diagnostic view; establish safe observation semantics for HW-106.
- **PAR-407 — Access policy:** Advanced diagnostic view; establish safe observation semantics for HW-106.
- **PAR-408 — Fixture prerequisite:** Advanced diagnostic view; establish safe observation semantics for HW-106.

## microSD socket

- **PAR-409 — Card presence:** Basic diagnostic view; establish safe observation semantics for HW-107.
- **PAR-410 — Mount state:** Basic diagnostic view; establish safe observation semantics for HW-107.
- **PAR-411 — Capacity (bytes):** Basic diagnostic view; establish safe observation semantics for HW-107.
- **PAR-412 — Free space (bytes):** Advanced diagnostic view; establish safe observation semantics for HW-107.
- **PAR-413 — Filesystem:** Advanced diagnostic view; establish safe observation semantics for HW-107.
- **PAR-414 — Read-only inspection:** Advanced diagnostic view; establish safe observation semantics for HW-107.
- **PAR-415 — Selected volume:** Additional diagnostic view; establish safe observation semantics for HW-107.
- **PAR-416 — Card metadata:** Additional diagnostic view; establish safe observation semantics for HW-107.

## Card presence / write protect detection

- **PAR-417 — Card present:** Basic diagnostic view; establish safe observation semantics for HW-114.
- **PAR-418 — Write-protect state:** Basic diagnostic view; establish safe observation semantics for HW-114.
- **PAR-419 — Detection availability:** Basic diagnostic view; establish safe observation semantics for HW-114.
- **PAR-420 — Last change:** Advanced diagnostic view; establish safe observation semantics for HW-114.
- **PAR-421 — Switch polarity:** Advanced diagnostic view; establish safe observation semantics for HW-114.
- **PAR-422 — Source evidence:** Advanced diagnostic view; establish safe observation semantics for HW-114.

## USB-C connector

- **PAR-423 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-115.
- **PAR-424 — Port role:** Basic diagnostic view; establish safe observation semantics for HW-115.
- **PAR-425 — Peer identity:** Basic diagnostic view; establish safe observation semantics for HW-115.
- **PAR-426 — Power state:** Advanced diagnostic view; establish safe observation semantics for HW-115.
- **PAR-427 — Data speed:** Advanced diagnostic view; establish safe observation semantics for HW-115.
- **PAR-428 — Connector inspection:** Advanced diagnostic view; establish safe observation semantics for HW-115.

## USB-C data path

- **PAR-429 — Link state:** Basic diagnostic view; establish safe observation semantics for HW-116.
- **PAR-430 — Data speed:** Basic diagnostic view; establish safe observation semantics for HW-116.
- **PAR-431 — Peer identity:** Basic diagnostic view; establish safe observation semantics for HW-116.
- **PAR-432 — Error count:** Advanced diagnostic view; establish safe observation semantics for HW-116.
- **PAR-433 — Protocol role:** Advanced diagnostic view; establish safe observation semantics for HW-116.
- **PAR-434 — Cable requirement:** Advanced diagnostic view; establish safe observation semantics for HW-116.

## USB-A connector

- **PAR-435 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-117.
- **PAR-436 — Port role:** Basic diagnostic view; establish safe observation semantics for HW-117.
- **PAR-437 — Peer identity:** Basic diagnostic view; establish safe observation semantics for HW-117.
- **PAR-438 — Power state:** Advanced diagnostic view; establish safe observation semantics for HW-117.
- **PAR-439 — Data speed:** Advanced diagnostic view; establish safe observation semantics for HW-117.
- **PAR-440 — Connector inspection:** Advanced diagnostic view; establish safe observation semantics for HW-117.

## USB-A data pair

- **PAR-441 — Link state:** Basic diagnostic view; establish safe observation semantics for HW-118.
- **PAR-442 — Data speed:** Basic diagnostic view; establish safe observation semantics for HW-118.
- **PAR-443 — Peer identity:** Basic diagnostic view; establish safe observation semantics for HW-118.
- **PAR-444 — Error count:** Advanced diagnostic view; establish safe observation semantics for HW-118.
- **PAR-445 — Protocol role:** Advanced diagnostic view; establish safe observation semantics for HW-118.
- **PAR-446 — Cable requirement:** Advanced diagnostic view; establish safe observation semantics for HW-118.

## Internal USB connector

- **PAR-447 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-119.
- **PAR-448 — Port role:** Basic diagnostic view; establish safe observation semantics for HW-119.
- **PAR-449 — Peer identity:** Basic diagnostic view; establish safe observation semantics for HW-119.
- **PAR-450 — Power state:** Advanced diagnostic view; establish safe observation semantics for HW-119.
- **PAR-451 — Data speed:** Advanced diagnostic view; establish safe observation semantics for HW-119.
- **PAR-452 — Connector inspection:** Advanced diagnostic view; establish safe observation semantics for HW-119.

## USB data protection

- **PAR-453 — Protection identity:** Basic diagnostic view; establish safe observation semantics for HW-120.
- **PAR-454 — Path state:** Basic diagnostic view; establish safe observation semantics for HW-120.
- **PAR-455 — Fault observation:** Basic diagnostic view; establish safe observation semantics for HW-120.
- **PAR-456 — Voltage rating (V):** Advanced diagnostic view; establish safe observation semantics for HW-120.
- **PAR-457 — Wiring evidence:** Advanced diagnostic view; establish safe observation semantics for HW-120.
- **PAR-458 — Inspection method:** Advanced diagnostic view; establish safe observation semantics for HW-120.

## USB serial / debug path

- **PAR-459 — Link state:** Basic diagnostic view; establish safe observation semantics for HW-121.
- **PAR-460 — Port role:** Basic diagnostic view; establish safe observation semantics for HW-121.
- **PAR-461 — Baud rate:** Basic diagnostic view; establish safe observation semantics for HW-121.
- **PAR-462 — Protocol:** Advanced diagnostic view; establish safe observation semantics for HW-121.
- **PAR-463 — Connection owner:** Advanced diagnostic view; establish safe observation semantics for HW-121.
- **PAR-464 — Debug access:** Advanced diagnostic view; establish safe observation semantics for HW-121.

## RS485 transceiver

- **PAR-465 — Link state:** Basic diagnostic view; establish safe observation semantics for HW-122.
- **PAR-466 — Data rate (baud):** Basic diagnostic view; establish safe observation semantics for HW-122.
- **PAR-467 — Direction:** Basic diagnostic view; establish safe observation semantics for HW-122.
- **PAR-468 — Frame format:** Advanced diagnostic view; establish safe observation semantics for HW-122.
- **PAR-469 — Error count:** Advanced diagnostic view; establish safe observation semantics for HW-122.
- **PAR-470 — Transceiver identity:** Advanced diagnostic view; establish safe observation semantics for HW-122.
- **PAR-471 — Known frame exchange:** Additional diagnostic view; establish safe observation semantics for HW-122.
- **PAR-472 — Peer configuration:** Additional diagnostic view; establish safe observation semantics for HW-122.

## RS485 A and B lines

- **PAR-473 — Line state:** Basic diagnostic view; establish safe observation semantics for HW-126.
- **PAR-474 — Wiring:** Basic diagnostic view; establish safe observation semantics for HW-126.
- **PAR-475 — Peer identity:** Basic diagnostic view; establish safe observation semantics for HW-126.
- **PAR-476 — Bus voltage (V):** Advanced diagnostic view; establish safe observation semantics for HW-126.
- **PAR-477 — Polarity:** Advanced diagnostic view; establish safe observation semantics for HW-126.
- **PAR-478 — Termination:** Advanced diagnostic view; establish safe observation semantics for HW-126.

## RS485 termination resistor

- **PAR-479 — Termination state:** Basic diagnostic view; establish safe observation semantics for HW-127.
- **PAR-480 — Resistance (ohm):** Basic diagnostic view; establish safe observation semantics for HW-127.
- **PAR-481 — Switch setting:** Basic diagnostic view; establish safe observation semantics for HW-127.
- **PAR-482 — Location:** Advanced diagnostic view; establish safe observation semantics for HW-127.
- **PAR-483 — Wiring evidence:** Advanced diagnostic view; establish safe observation semantics for HW-127.
- **PAR-484 — Fixture prerequisite:** Advanced diagnostic view; establish safe observation semantics for HW-127.

## RS485 input protection

- **PAR-485 — Protection identity:** Basic diagnostic view; establish safe observation semantics for HW-128.
- **PAR-486 — Fault observation:** Basic diagnostic view; establish safe observation semantics for HW-128.
- **PAR-487 — Voltage rating (V):** Basic diagnostic view; establish safe observation semantics for HW-128.
- **PAR-488 — Path state:** Advanced diagnostic view; establish safe observation semantics for HW-128.
- **PAR-489 — Wiring evidence:** Advanced diagnostic view; establish safe observation semantics for HW-128.
- **PAR-490 — Inspection method:** Advanced diagnostic view; establish safe observation semantics for HW-128.

## Rear M5-Bus connector

- **PAR-491 — Connector identity:** Basic diagnostic view; establish safe observation semantics for HW-133.
- **PAR-492 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-133.
- **PAR-493 — Supported functions:** Basic diagnostic view; establish safe observation semantics for HW-133.
- **PAR-494 — Pin mapping:** Advanced diagnostic view; establish safe observation semantics for HW-133.
- **PAR-495 — Voltage limits (V):** Advanced diagnostic view; establish safe observation semantics for HW-133.
- **PAR-496 — Fixture prerequisite:** Advanced diagnostic view; establish safe observation semantics for HW-133.

## Side Ext.Port connector

- **PAR-497 — Connector identity:** Basic diagnostic view; establish safe observation semantics for HW-134.
- **PAR-498 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-134.
- **PAR-499 — Supported functions:** Basic diagnostic view; establish safe observation semantics for HW-134.
- **PAR-500 — Pin mapping:** Advanced diagnostic view; establish safe observation semantics for HW-134.
- **PAR-501 — Voltage limits (V):** Advanced diagnostic view; establish safe observation semantics for HW-134.
- **PAR-502 — Fixture prerequisite:** Advanced diagnostic view; establish safe observation semantics for HW-134.

## Stamp expansion pads

- **PAR-503 — Connector identity:** Basic diagnostic view; establish safe observation semantics for HW-135.
- **PAR-504 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-135.
- **PAR-505 — Supported functions:** Basic diagnostic view; establish safe observation semantics for HW-135.
- **PAR-506 — Pin mapping:** Advanced diagnostic view; establish safe observation semantics for HW-135.
- **PAR-507 — Voltage limits (V):** Advanced diagnostic view; establish safe observation semantics for HW-135.
- **PAR-508 — Fixture prerequisite:** Advanced diagnostic view; establish safe observation semantics for HW-135.

## Internal I2C SDA

- **PAR-509 — Bus owner:** Basic diagnostic view; establish safe observation semantics for HW-136.
- **PAR-510 — Line role:** Basic diagnostic view; establish safe observation semantics for HW-136.
- **PAR-511 — Bus state:** Basic diagnostic view; establish safe observation semantics for HW-136.
- **PAR-512 — Bus frequency (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-136.
- **PAR-513 — Pin mapping:** Advanced diagnostic view; establish safe observation semantics for HW-136.
- **PAR-514 — Timeout state:** Advanced diagnostic view; establish safe observation semantics for HW-136.
- **PAR-515 — Bus error count:** Additional diagnostic view; establish safe observation semantics for HW-136.
- **PAR-516 — Bus timeout count:** Additional diagnostic view; establish safe observation semantics for HW-136.

## Internal I2C SCL

- **PAR-517 — Bus owner:** Basic diagnostic view; establish safe observation semantics for HW-137.
- **PAR-518 — Line role:** Basic diagnostic view; establish safe observation semantics for HW-137.
- **PAR-519 — Bus state:** Basic diagnostic view; establish safe observation semantics for HW-137.
- **PAR-520 — Bus frequency (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-137.
- **PAR-521 — Pin mapping:** Advanced diagnostic view; establish safe observation semantics for HW-137.
- **PAR-522 — Timeout state:** Advanced diagnostic view; establish safe observation semantics for HW-137.
- **PAR-523 — Bus error count:** Additional diagnostic view; establish safe observation semantics for HW-137.
- **PAR-524 — Bus timeout count:** Additional diagnostic view; establish safe observation semantics for HW-137.

## I/O expander 1

- **PAR-525 — Availability:** Basic diagnostic view; establish safe observation semantics for HW-138.
- **PAR-526 — Owner:** Basic diagnostic view; establish safe observation semantics for HW-138.
- **PAR-527 — Port state:** Basic diagnostic view; establish safe observation semantics for HW-138.
- **PAR-528 — Device identity:** Advanced diagnostic view; establish safe observation semantics for HW-138.
- **PAR-529 — Pin bindings:** Advanced diagnostic view; establish safe observation semantics for HW-138.
- **PAR-530 — Bus dependency:** Advanced diagnostic view; establish safe observation semantics for HW-138.

## I/O expander 2

- **PAR-531 — Availability:** Basic diagnostic view; establish safe observation semantics for HW-139.
- **PAR-532 — Owner:** Basic diagnostic view; establish safe observation semantics for HW-139.
- **PAR-533 — Port state:** Basic diagnostic view; establish safe observation semantics for HW-139.
- **PAR-534 — Device identity:** Advanced diagnostic view; establish safe observation semantics for HW-139.
- **PAR-535 — Pin bindings:** Advanced diagnostic view; establish safe observation semantics for HW-139.
- **PAR-536 — Bus dependency:** Advanced diagnostic view; establish safe observation semantics for HW-139.

## GPIO and SPI expansion signals

- **PAR-537 — Signal role:** Basic diagnostic view; establish safe observation semantics for HW-140.
- **PAR-538 — Owner:** Basic diagnostic view; establish safe observation semantics for HW-140.
- **PAR-539 — Pin mapping:** Basic diagnostic view; establish safe observation semantics for HW-140.
- **PAR-540 — Voltage limits (V):** Advanced diagnostic view; establish safe observation semantics for HW-140.
- **PAR-541 — Direction:** Advanced diagnostic view; establish safe observation semantics for HW-140.
- **PAR-542 — Bus dependency:** Advanced diagnostic view; establish safe observation semantics for HW-140.

## Expansion HVIN and BAT pins

- **PAR-543 — Pin role:** Basic diagnostic view; establish safe observation semantics for HW-141.
- **PAR-544 — Voltage (V):** Basic diagnostic view; establish safe observation semantics for HW-141.
- **PAR-545 — Source:** Basic diagnostic view; establish safe observation semantics for HW-141.
- **PAR-546 — Current limit (mA):** Advanced diagnostic view; establish safe observation semantics for HW-141.
- **PAR-547 — Power state:** Advanced diagnostic view; establish safe observation semantics for HW-141.
- **PAR-548 — Wiring evidence:** Advanced diagnostic view; establish safe observation semantics for HW-141.

## Tab5 keyboard controller

- **PAR-549 — Connection state:** Basic diagnostic view; establish safe observation semantics for HW-142.
- **PAR-550 — Key event:** Basic diagnostic view; establish safe observation semantics for HW-142.
- **PAR-551 — Firmware identity:** Basic diagnostic view; establish safe observation semantics for HW-142.
- **PAR-552 — Interface:** Advanced diagnostic view; establish safe observation semantics for HW-142.
- **PAR-553 — Polling rate (Hz):** Advanced diagnostic view; establish safe observation semantics for HW-142.
- **PAR-554 — Bus ownership:** Advanced diagnostic view; establish safe observation semantics for HW-142.
- **PAR-555 — Operating mode:** Additional diagnostic view; establish safe observation semantics for HW-142.
- **PAR-556 — Interrupt state:** Additional diagnostic view; establish safe observation semantics for HW-142.
- **PAR-557 — Supported mode list:** Additional diagnostic view; establish safe observation semantics for HW-142.

## Keyboard matrix

- **PAR-558 — Key state:** Basic diagnostic view; establish safe observation semantics for HW-143.
- **PAR-559 — Last key:** Basic diagnostic view; establish safe observation semantics for HW-143.
- **PAR-560 — Key events:** Basic diagnostic view; establish safe observation semantics for HW-143.
- **PAR-561 — Matrix mapping:** Advanced diagnostic view; establish safe observation semantics for HW-143.
- **PAR-562 — Rollover:** Advanced diagnostic view; establish safe observation semantics for HW-143.
- **PAR-563 — Debounce:** Advanced diagnostic view; establish safe observation semantics for HW-143.
- **PAR-564 — Key-up event:** Additional diagnostic view; establish safe observation semantics for HW-143.
- **PAR-565 — Chord observation:** Additional diagnostic view; establish safe observation semantics for HW-143.

## Keyboard RGB LED 1

- **PAR-566 — LED state:** Basic diagnostic view; establish safe observation semantics for HW-144.
- **PAR-567 — Color:** Basic diagnostic view; establish safe observation semantics for HW-144.
- **PAR-568 — Brightness (%):** Basic diagnostic view; establish safe observation semantics for HW-144.
- **PAR-569 — Pattern:** Advanced diagnostic view; establish safe observation semantics for HW-144.
- **PAR-570 — LED mapping:** Advanced diagnostic view; establish safe observation semantics for HW-144.
- **PAR-571 — Restore state:** Advanced diagnostic view; establish safe observation semantics for HW-144.
- **PAR-572 — Visual color observation:** Additional diagnostic view; establish safe observation semantics for HW-144.

## Keyboard RGB LED 2

- **PAR-573 — LED state:** Basic diagnostic view; establish safe observation semantics for HW-145.
- **PAR-574 — Color:** Basic diagnostic view; establish safe observation semantics for HW-145.
- **PAR-575 — Brightness (%):** Basic diagnostic view; establish safe observation semantics for HW-145.
- **PAR-576 — Pattern:** Advanced diagnostic view; establish safe observation semantics for HW-145.
- **PAR-577 — LED mapping:** Advanced diagnostic view; establish safe observation semantics for HW-145.
- **PAR-578 — Restore state:** Advanced diagnostic view; establish safe observation semantics for HW-145.
- **PAR-579 — Visual color observation:** Additional diagnostic view; establish safe observation semantics for HW-145.

## Enclosure

- **PAR-580 — Visual condition:** Basic diagnostic view; establish safe observation semantics for HW-151.
- **PAR-581 — Damage observation:** Basic diagnostic view; establish safe observation semantics for HW-151.
- **PAR-582 — Fastener condition:** Basic diagnostic view; establish safe observation semantics for HW-151.
- **PAR-583 — Material:** Advanced diagnostic view; establish safe observation semantics for HW-151.
- **PAR-584 — Inspection date:** Advanced diagnostic view; establish safe observation semantics for HW-151.
- **PAR-585 — Notes:** Advanced diagnostic view; establish safe observation semantics for HW-151.

## Display glass

- **PAR-586 — Visual condition:** Basic diagnostic view; establish safe observation semantics for HW-152.
- **PAR-587 — Scratches:** Basic diagnostic view; establish safe observation semantics for HW-152.
- **PAR-588 — Cracks:** Basic diagnostic view; establish safe observation semantics for HW-152.
- **PAR-589 — Surface cleanliness:** Advanced diagnostic view; establish safe observation semantics for HW-152.
- **PAR-590 — Inspection date:** Advanced diagnostic view; establish safe observation semantics for HW-152.
- **PAR-591 — Notes:** Advanced diagnostic view; establish safe observation semantics for HW-152.

## Camera window

- **PAR-592 — Visual condition:** Basic diagnostic view; establish safe observation semantics for HW-153.
- **PAR-593 — Obstruction:** Basic diagnostic view; establish safe observation semantics for HW-153.
- **PAR-594 — Scratches:** Basic diagnostic view; establish safe observation semantics for HW-153.
- **PAR-595 — Surface cleanliness:** Advanced diagnostic view; establish safe observation semantics for HW-153.
- **PAR-596 — Inspection date:** Advanced diagnostic view; establish safe observation semantics for HW-153.
- **PAR-597 — Notes:** Advanced diagnostic view; establish safe observation semantics for HW-153.

## Tripod mounting nut

- **PAR-598 — Visual condition:** Basic diagnostic view; establish safe observation semantics for HW-154.
- **PAR-599 — Thread condition:** Basic diagnostic view; establish safe observation semantics for HW-154.
- **PAR-600 — Mount size:** Basic diagnostic view; establish safe observation semantics for HW-154.
- **PAR-601 — Fastener condition:** Advanced diagnostic view; establish safe observation semantics for HW-154.
- **PAR-602 — Inspection date:** Advanced diagnostic view; establish safe observation semantics for HW-154.
- **PAR-603 — Notes:** Advanced diagnostic view; establish safe observation semantics for HW-154.

## Battery latch and rails

- **PAR-604 — Latch condition:** Basic diagnostic view; establish safe observation semantics for HW-155.
- **PAR-605 — Rail condition:** Basic diagnostic view; establish safe observation semantics for HW-155.
- **PAR-606 — Retention observation:** Basic diagnostic view; establish safe observation semantics for HW-155.
- **PAR-607 — Wear:** Advanced diagnostic view; establish safe observation semantics for HW-155.
- **PAR-608 — Inspection date:** Advanced diagnostic view; establish safe observation semantics for HW-155.
- **PAR-609 — Notes:** Advanced diagnostic view; establish safe observation semantics for HW-155.

