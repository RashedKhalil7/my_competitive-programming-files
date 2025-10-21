import numpy as np
import matplotlib.pyplot as plt
from sklearn.linear_model import LinearRegression

# Generate random x values
np.random.seed(42)  # For reproducibility
X = np.random.rand(50, 1) * 10  # Random values between 0 and 10

# Generate y values using the line equation with some noise
y = 2 * X + 3 + np.random.randn(50, 1) * 2  # Adding small random noise

# Create and train the model
model = LinearRegression()
model.fit(X, y)

# Get the learned slope (m) and intercept (b)
m_learned = model.coef_[0][0]  # Slope
b_learned = model.intercept_[0]  # Intercept

print(f"Learned Equation: y = {m_learned:.2f}x + {b_learned:.2f}")

# Generate predictions
y_pred = model.predict(X)

# Plot data points
plt.scatter(X, y, color="blue", label="Original Data")

# Plot the learned line
plt.plot(X, y_pred, color="red", linewidth=2, label="Best-Fit Line")

# Labels and legend
plt.xlabel("X (Input)")
plt.ylabel("Y (Output)")
plt.title("Linear Regression: Learning y = mx + b")
plt.legend()
plt.show()

