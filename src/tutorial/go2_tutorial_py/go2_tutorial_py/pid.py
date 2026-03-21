class PID:
    def __init__(self):
        self.kp = 0.0
        self.ki = 0.0
        self.kd = 0.0
        self.integral = 0.0
        self.prev_error = 0.0
        self.has_prev = False
        self.i_min = -1e3
        self.i_max = 1e3
        self.output_min = 0.0
        self.output_max = 1.0

    def compute(self, error: float, dt: float) -> float:
        if dt <= 0.0:
            dt = 1e-3
        self.integral += error * dt
        if self.integral > self.i_max:
            self.integral = self.i_max
        if self.integral < self.i_min:
            self.integral = self.i_min
        derivative = 0.0
        if self.has_prev:
            derivative = (error - self.prev_error) / dt
        else:
            derivative = 0.0
            self.has_prev = True
        self.prev_error = error
        u = self.kp * error + self.ki * self.integral + self.kd * derivative
        if u == 0.0:
            return 0.0
        sign = 1.0 if u > 0.0 else -1.0
        mag = abs(u)
        if mag > self.output_max:
            mag = self.output_max
        if mag < self.output_min:
            mag = self.output_min
        return sign * mag

    def reset(self):
        self.integral = 0.0
        self.prev_error = 0.0
        self.has_prev = False
