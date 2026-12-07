from z3 import Solver, Int, sat, Real


s = Solver()
P = {}

def pt(name):
    if name not in P:
        P[name] = (Real(f"{name}_x"), Real(f"{name}_y"))
    return P[name]

while True:
    try:
        line = input()
    except:
        break;

    if "at" in line:
        things = line.split()
        name = things[0]
        pos = things[3]
        x, y = map(int, pos.split(','))
        px, py = pt(name)
        s.add(px == x, py == y)
    if "between" in line:
        things = line.split()
        name = things[0]
        betw1 = things[3]
        betw2 = things[5]

        (nx, ny) = pt(name)
        (a1x, a1y) = pt(betw1)
        (a2x, a2y) = pt(betw2)

        s.add(2 * nx == a1x + a2x, 2 * ny == a1y + a2y)
    if "from" in line:
        things = line.split()
        name = things[0]
        (x, y) = map(int, things[2].split(','))
        other = things[4]

        (nx, ny) = pt(name)
        (ox, oy) = pt(other)
        s.add(ox + x == nx, oy + y == ny)

print(s.check())

if s.check() == sat:
    m = s.model()
    for name in P:
        px, py = P[name]
        print(name, m.eval(px), m.eval(py))
    px, py = P["X"]
    print("X", m.eval(px), m.eval(py))

