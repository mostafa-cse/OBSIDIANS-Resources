array<Int, 3> extendedgcd(Int a, Int b) {
    auto oa = a, ob = b;
    Int x = 0, y = 1, u = 1, v = 0;
    while (a != 0) {
        auto q = b / a, r = b % a;
        auto m = x - u * q, n = y - v * q;
        b = a, a = r, x = u, y = v, u = m, v = n;
    }
    assert(oa * x + ob * y == b);
    return {x, y, b};
}
struct chineseremainder {
    Int a = 0, m = 0;
    void add(Int b, Int n) {
        b = (b % n + n) % n;
        if (m == -1)
            return;
        if (m == 0) {
            a = b;
            m = n;
            return;
        }
        auto [u, v, g] = extendedgcd(m, n);
        if ((a - b) % g != 0) {
            m = -1;
            return;
        }
        Int lam = (a - b) / g;
        m = m / g * n;
        a = b + (lam * v) % m * n;

        a = (a % m + m) % m;
    }
    Int get(Int x) { return a + m * x; }
};
