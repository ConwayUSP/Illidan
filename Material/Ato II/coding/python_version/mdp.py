from dataclasses import dataclass
import numpy as np

@dataclass
class MDP:
    T: np.ndarray         # (A, S, S)
    R: np.ndarray         # (A, S, S)
    gamma: float
