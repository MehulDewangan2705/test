#include <bits/stdc++.h>
using namespace std;

// Convert string number in given base to decimal
long long toDecimal(string s, int base) {
    long long val = 0;
    for (char c : s) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = 10 + (tolower(c) - 'a'); // handle hex-like digits
        val = val * base + digit;
    }
    return val;
}

// Lagrange Interpolation to find polynomial value at x=0 (secret)
long long lagrangeInterpolation(vector<pair<long long,long long>> points, int k) {
    long long secret = 0;
    for (int i = 0; i < k; i++) {
        long long xi = points[i].first;
        long long yi = points[i].second;

        long double term = yi;
        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            term *= (0.0 - points[j].first) * 1.0 / (xi - points[j].first);
        }
        secret += round(term); // round to nearest integer
    }
    return secret;
}

int main() {
    int n, k;
    cout << "Enter n and k: ";
    cin >> n >> k;

    vector<pair<long long,long long>> points; // (x,y) pairs
    for (int i = 0; i < n; i++) {
        int idx, base;
        string value;
        cout << "Enter index, base, value: ";
        cin >> idx >> base >> value;

        long long y = toDecimal(value, base);
        points.push_back({idx, y});
    }

    // Pick first k points to reconstruct polynomial
    vector<pair<long long,long long>> subset(points.begin(), points.begin() + k);
    long long secret = lagrangeInterpolation(subset, k);

    cout << "\nComputed Secret: " << secret << endl;

    // Check for wrong shares
    cout << "Checking shares against polynomial...\n";
    for (auto &p : points) {
        long long x = p.first, y = p.second;

        // Recompute y using polynomial (Lagrange interpolation again with subset)
        long double fx = 0;
        for (int i = 0; i < k; i++) {
            long double term = subset[i].second;
            for (int j = 0; j < k; j++) {
                if (i == j) continue;
                term *= (x - subset[j].first) * 1.0 / (subset[i].first - subset[j].first);
            }
            fx += term;
        }

        if (llround(fx) != y) {
            cout << "Share at x=" << x << " is WRONG ❌ (Expected " << llround(fx) << " but got " << y << ")\n";
        } else {
            cout << "Share at x=" << x << " is correct ✅\n";
        }
    }

    return 0;
}