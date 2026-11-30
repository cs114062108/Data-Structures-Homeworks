#include <bits/stdc++.h>
using namespace std;

int N;
vector<pair<int, int>> v;
vector<int> invs;

// [l, r)
void dc(int l, int r) {
    if (r - l <= 1) return;
    int m = (l + r) / 2;

    dc(l, m);
    dc(m, r);

    int ptr1 = l, ptr2 = m;
    vector<pair<int, int>> tmp(r-l);
    int ptr3 = 0;

    for (int _ = 0; _ < r-l ; _++){
        if (ptr1 == m) {
            // use right array
            tmp[ptr3++] = v[ptr2++];
        } else if (ptr2 == r) {
            // use left array
            tmp[ptr3++] = v[ptr1++];
        } else {
            if (v[ptr1].first > v[ptr2].first) {
                // use right array
                invs[v[ptr2].second] += m-ptr1;
                tmp[ptr3++] = v[ptr2++];
            } else {
                // use left array
                tmp[ptr3++] = v[ptr1++];
            }
        }
    }

    for (int i = 0; i < r - l; i++){
        v[l + i] = tmp[i];
    }
}

int main() {
    // input
    cin >> N;
    v.resize(N);
    invs.resize(N);
    for (int i = 0; i < N ; i++){
        cin >> v[i].first;
        v[i].second = i;
    }

    // DC
    dc(0, N);

    // output
    long long total = 0;
    for (int i = 0; i < N ; i++){
        cout << invs[i] << " \n"[i == N-1];
        total += invs[i];
    }
    cout << total << "\n";
}
