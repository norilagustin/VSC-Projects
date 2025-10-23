import random
from Gameoflife import count_neighbors, step, make_grid

def test_count_neighbors_no_wrap():
    grid = [
        [0, 1, 0],
        [1, 1, 0],
        [0, 0, 0],
    ]
    assert count_neighbors(grid, 0, 0, wrap=False) == 3
    assert count_neighbors(grid, 1, 2, wrap=False) == 1

def test_count_neighbors_wrap():
    # 2x2 grid to exercise toroidal wrapping
    grid = [
        [1, 0],
        [0, 0],
    ]
    # neighbors of (0,1) with wrapping: should see (0,0) and wrapped (0,0) via opposite edges -> 2
    assert count_neighbors(grid, 0, 1, wrap=True) == 2

def test_step_block_stable():
    block = [
        [1, 1],
        [1, 1],
    ]
    assert step(block, wrap=False) == block

def test_step_blinker_oscillator():
    blinker_h = [
        [0, 0, 0],
        [1, 1, 1],
        [0, 0, 0],
    ]
    blinker_v = [
        [0, 1, 0],
        [0, 1, 0],
        [0, 1, 0],
    ]
    assert step(blinker_h, wrap=False) == blinker_v
    # stepping again returns original horizontal
    assert step(step(blinker_h, wrap=False), wrap=False) == blinker_h

def test_make_grid_edge_probabilities():
    assert make_grid(2, 3, alive_prob=1.0) == [[1, 1, 1], [1, 1, 1]]
    assert make_grid(2, 3, alive_prob=0.0) == [[0, 0, 0], [0, 0, 0]]