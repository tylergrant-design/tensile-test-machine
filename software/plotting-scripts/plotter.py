import serial
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
import collections

# --- CONFIGURATION ---
SERIAL_PORT = 'COM5'  # CHANGE THIS to your actual port (e.g., /dev/ttyUSB0 on Linux/Mac)
BAUD_RATE = 115200      # Match your Arduino code
MAX_POINTS = 500      # Keep the last 500 points to avoid lag

# Data storage
displacements = collections.deque(maxlen=MAX_POINTS)
weights = collections.deque(maxlen=MAX_POINTS)

# Setup Serial
try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)
    print(f"Connected to {SERIAL_PORT}")
except:
    print(f"Could not connect to {SERIAL_PORT}. Check your connections!")
    exit()

# Setup Plot
fig, ax = plt.subplots()
line, = ax.plot([], [], 'b-', lw=2)

ax.set_title('Live Tensile Test: Load vs Displacement')
ax.set_xlabel('Displacement (mm)')
ax.set_ylabel('Load (kg)')
ax.grid(True)

def update(frame):
    # Read all waiting lines to prevent lag
    while ser.in_waiting:
        try:
            line_data = ser.readline().decode('utf-8').strip()
            
            # Skip empty lines or metadata
            if not line_data or "]" in line_data:
                continue
            
            # Parse your format: "steps, displacement, weight"
            parts = line_data.split(',')
            if len(parts) >= 3:
                # We assume index 1 is displacement, index 2 is weight
                disp = float(parts[1])
                weight = float(parts[2])

                # Append absolute values (fix negative readings)
                displacements.append(abs(disp))
                weights.append(weight)
                
        except ValueError:
            pass  # Ignore bad data lines
            
    # Update graph
    line.set_data(displacements, weights)
    
    # Dynamic Axis Scaling
    if len(displacements) > 0:
        ax.set_xlim(0, max(displacements) * 1.1)
        ax.set_ylim(0, max(weights) * 1.1 + 1)
    
    return line,

# Run Animation
ani = FuncAnimation(fig, update, interval=100) # Update every 100ms
plt.show()

ser.close()