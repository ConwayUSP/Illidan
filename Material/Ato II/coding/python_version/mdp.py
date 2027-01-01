from dataclasses import dataclass
import numpy as np

@dataclass
class MDP:
    P: np.ndarray         # (A, S, S)
    T: np.ndarray         # (A, S, S)
    gamma: float
