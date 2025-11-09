import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

def animate_gwo_convergence():
    """
    Simple 2D convergence animation for Grey Wolf Optimization
    Shows only the fitness curve over iterations
    """
    
    # Try to load data from CSV file, otherwise use sample data
    try:
        data = pd.read_csv('gwo_convergence.csv')
        iterations = data['Iteration'].values
        fitness_values = data['Best_Fitness'].values
    except FileNotFoundError:
        print("CSV file not found. Using sample data...")
        iterations = np.arange(1, 101)
        fitness_values = 1.0 / (iterations ** 1.5) + 1e-20
    
    # Create figure and axis
    fig, ax = plt.subplots(figsize=(10, 6))
    
    # Set up the plot
    ax.set_xlim(1, len(iterations))
    ax.set_ylim(fitness_values.min()/2, fitness_values.max()*2)
    ax.set_yscale('log')
    ax.set_xlabel('Iteration')
    ax.set_ylabel('Best Fitness (log scale)')
    ax.set_title('Grey Wolf Optimization Convergence')
    ax.grid(True, which='both', linestyle='--', alpha=0.3)
    
    # Initialize line and current point
    line, = ax.plot([], [], 'b-', linewidth=2, label='Best Fitness')
    current_point, = ax.plot([], [], 'ro', markersize=6, alpha=0.8)
    ax.legend()
    
    # Data containers
    x_data, y_data = [], []
    
    # Animation function
    def animate(frame):
        # Add new data point
        x_data.append(iterations[frame])
        y_data.append(fitness_values[frame])
        
        # Update line and point
        line.set_data(x_data, y_data)
        current_point.set_data([x_data[-1]], [y_data[-1]])
        
        # Update title with current information
        ax.set_title(f'GWO Convergence - Iteration {frame + 1}\nFitness: {y_data[-1]:.2e}')
        
        return line, current_point
    
    # Create animation
    anim = FuncAnimation(fig, animate, frames=len(iterations), 
                        interval=100, blit=True, repeat=False)
    
    plt.tight_layout()
    plt.show()
    
    return anim

# Run the animation
if __name__ == "__main__":
    anim = animate_gwo_convergence()
