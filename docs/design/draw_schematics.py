"""
Hardware circuit schematics for the report, Section 3 (Design).

The figures are drawn with schemdraw (not Proteus, as the course asks).
Pins follow ROL_REHBERLERI/00_GENEL.md and firmware/*/config.h.

Run:  python draw_schematics.py
Needs: pip install schemdraw matplotlib
Writes fig3_1_patient_unit, fig3_2_caregiver_station and fig3_3_link
(.png at 300 dpi for Word, .svg for scaling) next to this script.
"""
import os

import schemdraw
import schemdraw.elements as elm

schemdraw.use('matplotlib')
OUT_DIR = os.path.dirname(os.path.abspath(__file__))

UNIT = 2.0            # length of a resistor / LED / button
FONT = 11
EDGE = 0.5            # schemdraw Ic: distance from the box edge to the first pin


# ---------------------------------------------------------------------------
# Helpers
# ---------------------------------------------------------------------------
def pin_pos(y, size):
    """schemdraw places a side pin at EDGE + pos * (size - 2*EDGE).
    pos = 0 is treated as "not given", so keep it slightly above zero."""
    return max(1e-3, (y - EDGE) / (size - 2 * EDGE))


def box(title, width, height, right=(), left=(), top=(), bottom=(),
        plblsize=FONT - 1, title_size=FONT + 2, title_loc='center'):
    """A box with named pins at absolute positions measured from its bottom-left corner."""
    pins = []
    for name, y in right:
        pins.append(elm.IcPin(name=name, side='right', pos=pin_pos(y, height)))
    for name, y in left:
        pins.append(elm.IcPin(name=name, side='left', pos=pin_pos(y, height)))
    for name, x in top:
        pins.append(elm.IcPin(name=name, side='top', pos=pin_pos(x, width)))
    for name, x in bottom:
        pins.append(elm.IcPin(name=name, side='bottom', pos=pin_pos(x, width)))
    ic = elm.Ic(pins=pins, size=(width, height), plblsize=plblsize)
    ic.theta(0)   # never inherit the direction of the previous element
    return ic.label(title, loc=title_loc, fontsize=title_size)


def place(d, ic, anchor=None, at=(0, 0)):
    """Add a box so that pin `anchor` (or its corner) sits on point `at`."""
    ic.at(at)
    if anchor is not None:
        ic.anchor(anchor)
    return d.add(ic)


def ground_at(d, xy):
    d.add(elm.Ground().at(xy))


def vdd_at(d, xy, text='+5V'):
    d.add(elm.Vdd().at(xy).label(text, fontsize=FONT - 1))


def note(d, xy, text, size=FONT - 1, halign='left'):
    d.add(elm.Label().at(xy).label(text, fontsize=size, halign=halign, valign='center'))


# --- chains to the right of a board pin -------------------------------------
def r_button(d, start, x_end, text):
    """pin -> push button -> GND (INPUT_PULLUP in software, no resistor)."""
    d.add(elm.Line().right(0.75).at(start))
    d.add(elm.Button().right(UNIT).label(text, fontsize=FONT - 1))
    d.add(elm.Line().right().tox(x_end))
    ground_at(d, d.here)


def r_led(d, start, x_end, text, color=None):
    """pin -> 330 ohm -> LED anode, cathode -> GND."""
    d.add(elm.Line().right(0.75).at(start))
    d.add(elm.Resistor().right(UNIT).label('330 Ω', fontsize=FONT - 1))
    led = elm.LED().right(UNIT).label(text, loc='bottom', fontsize=FONT - 1)
    if color:
        led.fill(color)
    d.add(led)
    d.add(elm.Line().right().tox(x_end))
    ground_at(d, d.here)


def r_net(d, start, text):
    """Open net terminal: the wire continues to the named point."""
    d.add(elm.Line().right(1.0).at(start))
    d.add(elm.Dot(open=True))
    note(d, (d.here[0] + 0.3, d.here[1]), text)


def r_servo(d, start, x_mod, x_end, title):
    """pin -> servo signal (orange); servo V+ (red) -> +5V SERVO; servo GND (brown) -> GND."""
    d.add(elm.Line().right().at(start).tox(x_mod))
    s = place(d, box(title, 4.6, 2.0, left=[('SIG', 1.0)], right=[('V+', 1.5), ('GND', 0.5)],
                     plblsize=FONT - 2, title_size=FONT - 1), anchor='SIG', at=d.here)
    d.add(elm.Line().right().at(s.absanchors['V+']).tox(x_end))
    vdd_at(d, d.here, '+5V SERVO')
    d.add(elm.Line().right().at(s.absanchors['GND']).tox(x_end))
    ground_at(d, d.here)


def r_buzzer(d, start, x_mod, x_end, title):
    d.add(elm.Line().right().at(start).tox(x_mod))
    b = place(d, box(title, 4.6, 1.4, left=[('+', 0.7)], right=[('−', 0.7)],
                     plblsize=FONT - 1, title_size=FONT - 1), anchor='+', at=d.here)
    d.add(elm.Line().right().at(b.absanchors['−']).tox(x_end))
    ground_at(d, d.here)


# --- chains to the left of a board pin --------------------------------------
def l_ldr(d, start, x_node, x_vdd, text):
    """+5V - LDR - node - 10k - GND, node -> analog pin (voltage divider)."""
    d.add(elm.Line().left().at(start).tox(x_node))
    node = d.here
    d.add(elm.Dot())
    d.add(elm.Photoresistor().left(UNIT).label(text, fontsize=FONT - 1))
    d.add(elm.Line().left().tox(x_vdd))
    vdd_at(d, d.here)
    d.add(elm.Resistor().down(1.8).at(node).label('10 kΩ', loc='bottom', fontsize=FONT - 1))
    ground_at(d, d.here)


def l_net(d, start, text):
    d.add(elm.Line().left(1.0).at(start))
    d.add(elm.Dot(open=True))
    note(d, (d.here[0] - 0.3, d.here[1]), text, halign='right')


def l_lcd(d, a, x_pin):
    """I2C LCD: SDA -> A4, SCL -> A5, VCC -> +5V, GND -> GND."""
    lcd = place(d, box('16×2 LCD\n+ PCF8574 I2C\nadapter\n(addr. 0x27 / 0x3F)', 5.0, 4.0,
                       right=[('SDA', 2.5), ('SCL', 1.5)], left=[('VCC', 2.5), ('GND', 1.5)],
                       plblsize=FONT - 2, title_size=FONT - 1),
                anchor='SDA', at=(x_pin, a['A4 SDA'][1]))
    d.add(elm.Line().left().at(a['A4 SDA']).tox(lcd.absanchors['SDA'][0]))
    d.add(elm.Line().left().at(a['A5 SCL']).tox(lcd.absanchors['SCL'][0]))
    d.add(elm.Line().left(1.0).at(lcd.absanchors['VCC']))
    vdd_at(d, d.here)
    d.add(elm.Line().left(1.0).at(lcd.absanchors['GND']))
    ground_at(d, d.here)


# ---------------------------------------------------------------------------
# Figure 3.1 - Patient Unit
# ---------------------------------------------------------------------------
def patient_unit():
    d = schemdraw.Drawing(show=False)
    d.config(unit=UNIT, fontsize=FONT)
    W, H = 5.0, 27.5
    right = [('D2', 26.0), ('D3 ~', 23.5), ('D4', 21.0), ('D5 ~', 18.5), ('D6 ~', 15.5),
             ('D7', 13.0), ('D8', 11.5), ('D9', 10.0), ('D10', 9.0), ('D11', 7.5),
             ('D12', 5.5)]
    left = [('D0 RX', 26.0), ('D1 TX', 25.0), ('A0', 22.0), ('A1', 18.5), ('A2', 15.0),
            ('A3', 10.5), ('A4 SDA', 6.0), ('A5 SCL', 5.0)]
    ard = place(d, box('Arduino\nUno R3\n#1\n\nPATIENT\nUNIT', W, H, right=right, left=left,
                       top=[('5V', W / 2)], bottom=[('GND', W / 2)]))
    a = ard.absanchors

    # Logic power: the +5V symbols are the Arduino 5V pin
    vdd_at(d, a['5V'])
    ground_at(d, a['GND'])

    x_mod = W + 3.0            # where the servo / buzzer boxes start
    x_end = W + 14.0           # column of the right-hand GND / servo-rail symbols

    r_button(d, a['D2'], x_end, 'Finger button')
    r_servo(d, a['D3 ~'], x_mod, x_end, 'SG90 Servo 1\n(Morning lock)')
    r_button(d, a['D4'], x_end, 'Low-SpO₂ button')
    r_servo(d, a['D5 ~'], x_mod, x_end, 'SG90 Servo 2\n(Noon lock)')
    r_servo(d, a['D6 ~'], x_mod, x_end, 'SG90 Servo 3\n(Evening lock)')
    r_led(d, a['D7'], x_end, 'LED 1 (Morning)')
    r_led(d, a['D8'], x_end, 'LED 2 (Noon)')
    r_net(d, a['D9'], 'LINK RX  ←  Station D10')
    r_net(d, a['D10'], 'LINK TX  →  Station D9')
    r_led(d, a['D11'], x_end, 'LED 3 (Evening)')
    r_buzzer(d, a['D12'], x_mod, x_end, 'Active buzzer\nTMB12A05')

    # USB serial (on-board USB converter): test commands in, debug messages out
    l_net(d, a['D0 RX'], 'USB serial  ←  PC (test commands)')
    l_net(d, a['D1 TX'], 'USB serial  →  PC (debug, 115200 baud)')

    # LDR voltage dividers on A0..A2 (lid sensors)
    for pin, text in (('A0', 'LDR 1 (Morning)'), ('A1', 'LDR 2 (Noon)'), ('A2', 'LDR 3 (Evening)')):
        l_ldr(d, a[pin], -2.5, -6.5, text)

    # Pulse potentiometer: wiper on A3, outer legs to +5V and GND
    d.add(elm.Line().left().at(a['A3']).tox(-4.5))
    pot = d.add(elm.Potentiometer().down(2.4).at(d.here).anchor('tap')
                .label('Pulse pot\n10 kΩ', loc='top', fontsize=FONT - 1))
    vdd_at(d, pot.absanchors['start'])
    ground_at(d, pot.absanchors['end'])

    # I2C LCD on A4 / A5
    l_lcd(d, a, -3.0)

    # Servo power supply: separate +5V SERVO rail, common ground
    x0, y0 = W + 4.0, 0.5
    src = d.add(elm.SourceV().up(3.0).at((x0, y0))
                .label('5 V / 2 A\nadapter\n(DC jack)', loc='bottom', fontsize=FONT - 1))
    d.add(elm.Line().right(4.0).at(src.absanchors['end']))
    top_node = d.here
    d.add(elm.Dot())
    d.add(elm.Line().right().tox(x_end))
    vdd_at(d, d.here, '+5V SERVO')
    d.add(elm.Capacitor(polar=True).down(3.0).at(top_node)
          .label('470 µF\n16 V', loc='bottom', fontsize=FONT - 1))
    d.add(elm.Dot())
    d.add(elm.Line().left().tox(x0))
    d.add(elm.Line().right(1.5).at((top_node[0], y0)))
    ground_at(d, d.here)

    note(d, (-14.5, -2.4),
         '+5V = Arduino 5V pin (logic rail).    +5V SERVO = 5 V / 2 A adapter '
         '(servo rail, NOT connected to the Arduino 5V pin).\n'
         'All ground symbols are one common GND: Arduino GND, adapter (−) and the '
         'Caregiver Station GND (link cable).\n'
         'Buttons use the internal pull-up resistors (INPUT_PULLUP).    ~ = PWM pin.    '
         'D13 drives the on-board LED (heartbeat).\n'
         'The Arduino itself is powered through its USB connector (laptop or phone charger).')
    return d


# ---------------------------------------------------------------------------
# Figure 3.2 - Caregiver Station
# ---------------------------------------------------------------------------
def caregiver_station():
    d = schemdraw.Drawing(show=False)
    d.config(unit=UNIT, fontsize=FONT)
    W, H = 6.0, 20.0
    right = [('D2', 18.5), ('D3', 16.5), ('D4', 14.5), ('D5', 12.3), ('D6', 10.0),
             ('D7', 8.0), ('D8', 6.0), ('D9', 3.6), ('D10', 2.6)]
    left = [('D0 RX', 18.5), ('D1 TX', 17.5), ('A4 SDA', 14.5), ('A5 SCL', 13.5)]
    ard = place(d, box('Arduino\nUno R3\n#2\n\nCAREGIVER\nSTATION', W, H, right=right, left=left,
                       top=[('5V', W / 2)], bottom=[('GND', W / 2)]))
    a = ard.absanchors
    vdd_at(d, a['5V'])
    ground_at(d, a['GND'])

    x_mod = W + 3.0
    x_end = W + 12.5
    r_button(d, a['D2'], x_end, 'ACK button')
    r_button(d, a['D3'], x_end, 'REMOTE UNLOCK button')
    r_button(d, a['D4'], x_end, 'MUTE button')
    r_buzzer(d, a['D5'], x_mod, x_end, 'Active buzzer\nTMB12A05')
    r_led(d, a['D6'], x_end, 'Green LED (OK)', '#3cb043')
    r_led(d, a['D7'], x_end, 'Yellow LED (dose due)', '#f2c200')
    r_led(d, a['D8'], x_end, 'Red LED (alarm)', '#d62828')
    r_net(d, a['D9'], 'LINK RX  ←  Patient D10')
    r_net(d, a['D10'], 'LINK TX  →  Patient D9')

    l_net(d, a['D0 RX'], 'USB  ←  PC dashboard commands')
    l_net(d, a['D1 TX'], 'USB  →  PC, JSON lines, 115200 baud')

    l_lcd(d, a, -3.0)

    note(d, (-12.0, -2.4),
         '+5V = Arduino 5V pin.    All ground symbols are one common GND '
         '(also joined to the Patient Unit GND through the link cable).\n'
         'Buttons use the internal pull-up resistors (INPUT_PULLUP).    '
         'The station is powered over USB from the PC.')
    return d


# ---------------------------------------------------------------------------
# Figure 3.3 - Wired link and power between the units
# ---------------------------------------------------------------------------
def link_diagram():
    d = schemdraw.Drawing(show=False)
    d.config(unit=UNIT, fontsize=FONT)
    pat = place(d, box('Arduino Uno #1 – PATIENT UNIT', 6.0, 6.0,
                       right=[('D10 (TX)', 4.5), ('D9 (RX)', 3.0), ('GND', 1.5)],
                       left=[('USB', 4.5), ('GND ', 1.5)], title_loc='top'))
    sta = place(d, box('Arduino Uno #2 – CAREGIVER STATION', 6.0, 6.0,
                       left=[('D9 (RX)', 4.5), ('D10 (TX)', 3.0), ('GND', 1.5)],
                       right=[('USB', 3.0)], title_loc='top'), at=(15.5, 0))
    p, s = pat.absanchors, sta.absanchors
    d.add(elm.Arrow().at(p['D10 (TX)']).to(s['D9 (RX)'])
          .label('serial data: Patient → Station', fontsize=FONT - 1))
    d.add(elm.Arrow().at(s['D10 (TX)']).to(p['D9 (RX)'])
          .label('serial data: Station → Patient', fontsize=FONT - 1))
    d.add(elm.Line().at(p['GND']).to(s['GND']).label('common GND', fontsize=FONT - 1))
    note(d, ((p['GND'][0] + s['GND'][0]) / 2, -0.6),
         'Link cable: 3 wires, SoftwareSerial 9600 baud, TX and RX crossed', halign='center')

    pc = place(d, box('PC\nPython / Flask\ndashboard', 4.4, 3.0, left=[('USB', 1.5)],
                      title_size=FONT), anchor='USB', at=(s['USB'][0] + 5.5, s['USB'][1]))
    d.add(elm.Line().at(s['USB']).to(pc.absanchors['USB'])
          .label('USB, 115200 baud\nJSON lines / commands', fontsize=FONT - 1))

    usb = place(d, box('USB power\n(laptop or\nphone charger)', 5.6, 2.4, right=[('5V', 1.2)],
                       title_size=FONT, title_loc='center'),
                anchor='5V', at=(p['USB'][0] - 4.5, p['USB'][1]))
    d.add(elm.Line().at(usb.absanchors['5V']).to(p['USB']))
    sup = place(d, box('5 V / 2 A adapter\n+ 470 µF\n(+5V only\nto the servos)', 5.6, 2.6,
                       right=[('GND', 1.3)], title_size=FONT - 1),
                anchor='GND', at=(p['GND '][0] - 4.5, p['GND '][1]))
    d.add(elm.Line().at(sup.absanchors['GND']).to(p['GND ']).label('common GND', fontsize=FONT - 1))
    return d


def save(drawing, name):
    for ext in ('png', 'svg'):
        path = os.path.join(OUT_DIR, f'{name}.{ext}')
        if ext == 'png':
            drawing.save(path, dpi=300)
        else:
            drawing.save(path)
        print('wrote', path)


if __name__ == '__main__':
    save(patient_unit(), 'fig3_1_patient_unit')
    save(caregiver_station(), 'fig3_2_caregiver_station')
    save(link_diagram(), 'fig3_3_link')
