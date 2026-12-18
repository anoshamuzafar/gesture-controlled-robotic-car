import cv2
import time
import math
import mediapipe as mp
from collections import deque

# ---------- SETTINGS ----------
USE_SERIAL = True      # Pehle False rakho (sirf test). Nano connect ho to True.
PORT = "COM3"           # Device Manager mein dekho Nano ka COM port
BAUD = 9600
SEND_INTERVAL = 0.1     # har 100 ms pe command bhejo
STABLE_FRAMES = 5       # itne frames same gesture ho tab accept
NO_HAND_TIMEOUT = 0.5   # haath na ho to 0.5s baad STOP
THUMB_RATIO = 0.7       # thumb detect na ho to 0.6 karo, galti se ho to 0.8
# ------------------------------

ser = None
if USE_SERIAL:
    import serial
    ser = serial.Serial(PORT, BAUD, timeout=0.1)
    time.sleep(2)  # Nano reset hota hai connect pe

mp_hands = mp.solutions.hands
mp_draw = mp.solutions.drawing_utils
hands = mp_hands.Hands(max_num_hands=1,
                       min_detection_confidence=0.6,
                       min_tracking_confidence=0.5)

def dist(a, b):
    return math.hypot(a.x - b.x, a.y - b.y)

def finger_states(lm):
    """Return [thumb, index, middle, ring, pinky], 1 = khula, 0 = band"""
    wrist = lm[0]
    states = []
    # Thumb: tip, index-knuckle (5) se kitna door hai, haath ke size ke mutabiq
    hand_size = dist(lm[0], lm[9])
    states.append(1 if dist(lm[4], lm[5]) > THUMB_RATIO * hand_size else 0)
    # Baaki 4 fingers: tip wrist se pip joint ke muqable door hai to khula
    for tip, pip in [(8, 6), (12, 10), (16, 14), (20, 18)]:
        states.append(1 if dist(lm[tip], wrist) > dist(lm[pip], wrist) else 0)
    return states

def get_gesture(st):
    t, i, m, r, p = st
    fingers = (i, m, r, p)
    if fingers == (0, 0, 0, 0):
        return "C" if t else "S"
    if fingers == (1, 0, 0, 0):
        return "F"
    if fingers == (1, 1, 0, 0):
        return "B"
    if fingers == (1, 1, 1, 0):
        return "L"
    if fingers == (1, 1, 1, 1):
        return "O" if t else "R"
    return None  # unclear gesture

NAMES = {"S": "STOP", "F": "FORWARD", "B": "BACKWARD", "L": "LEFT",
         "R": "RIGHT", "O": "GRIP OPEN", "C": "GRIP CLOSE"}

cap = cv2.VideoCapture(0)
history = deque(maxlen=STABLE_FRAMES)
current = "S"
last_send = 0
last_hand_time = time.time()
debug_text = "no hand"

while True:
    ok, frame = cap.read()
    if not ok:
        break
    frame = cv2.flip(frame, 1)  # mirror
    rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
    result = hands.process(rgb)

    if result.multi_hand_landmarks:
        hand = result.multi_hand_landmarks[0]
        mp_draw.draw_landmarks(frame, hand, mp_hands.HAND_CONNECTIONS)
        st = finger_states(hand.landmark)
        debug_text = "T I M R P: " + " ".join(str(x) for x in st)
        g = get_gesture(st)
        last_hand_time = time.time()
        if g:
            history.append(g)
            if len(history) == STABLE_FRAMES and len(set(history)) == 1:
                current = g
    else:
        debug_text = "no hand"
        if time.time() - last_hand_time > NO_HAND_TIMEOUT:
            current = "S"
            history.clear()

    # command bhejo
    now = time.time()
    if now - last_send > SEND_INTERVAL:
        if ser:
            ser.write(current.encode())
        last_send = now

    cv2.putText(frame, f"{current}: {NAMES[current]}", (20, 50),
                cv2.FONT_HERSHEY_SIMPLEX, 1.2, (0, 255, 0), 3)
    cv2.putText(frame, debug_text, (20, 90),
                cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 0), 2)
    cv2.imshow("Gesture Car Control", frame)
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

if ser:
    ser.write(b"S")
    ser.close()
cap.release()
cv2.destroyAllWindows()