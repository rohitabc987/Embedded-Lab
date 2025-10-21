int series_sum(int k) {
    volatile int a, b, c, d, e, f, g;  // Dummy variables

    // Perform dummy computations to expand stack frame
    a = 10;
    b = a + 1;
    c = 5;
    d = a + b * c;
    e = d - b + 3;
    f = (a * b) + (c * d);
    g = (e + f) / 2;

    if (k <= 0)
        return 0;
    else
        return k + series_sum(k - 1);
}

int main(void) {
    int result = series_sum(10);
    while(1);
}

