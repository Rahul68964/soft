import numpy as np
import matplotlib.pyplot as plt
import pandas as pd
from matplotlib.animation import FuncAnimation

data = pd.read_csv('pso_data.csv')

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))

def animate(frame):
    ax1.clear()
    ax2.clear()
    
    current_data = data[data['iteration'] == frame]
    
    scatter = ax1.scatter(current_data['x'], current_data['y'], 
                         c=current_data['score'], cmap='viridis', s=50)
    ax1.set_xlim(-10, 10)
    ax1.set_ylim(-10, 10)
    ax1.set_title(f'Particle Positions - Iteration {frame}')
    ax1.set_xlabel('X Position')
    ax1.set_ylabel('Y Position')
    
    best_scores = []
    for i in range(frame + 1):
        iter_data = data[data['iteration'] == i]
        best_scores.append(iter_data['score'].min())
    
    ax2.plot(range(len(best_scores)), best_scores, 'b-')
    ax2.set_title('Best Score Over Time')
    ax2.set_xlabel('Iteration')
    ax2.set_ylabel('Best Score')
    ax2.set_yscale('log')


ani = FuncAnimation(fig, animate, frames=100, interval=200, repeat=True)
plt.tight_layout()
plt.show()
