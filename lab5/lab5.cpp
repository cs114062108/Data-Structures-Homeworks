// 14072 - RedCapeFlyingCat Watches the Penguins Swap
#include <iostream>
#include <vector>
using namespace std;

#define llint long long

struct Element{
    int val;
    int orig_idx;
    int idx_swapped;    // The index the element it was swapped with
};

vector<Element> arr;
vector<Element> temp;
vector<int> invs;
vector<int> swaps;  // swaps of each pass

void merge_sort(int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    merge_sort(left, mid);
    merge_sort(mid + 1, right);

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i].val > arr[j].val) {
            invs[arr[j].orig_idx] += (mid - i + 1);
            arr[i].idx_swapped = arr[j].orig_idx;

            /*
            for (int idx = i; idx <= mid; idx++) {
                int p = arr[j].orig_idx - arr[idx].orig_idx - 1;
                swaps[p] += 1;
            }
            */

            temp[k++] = arr[j++];
        } else {
            if (arr[i].idx_swapped != -1) {
                int p = arr[i].idx_swapped - arr[i].orig_idx - 1;
                swaps[p] += 1;
            }
            temp[k++] = arr[i++];
        }
    }
    while (i <= mid) {
        if (arr[i].idx_swapped != -1) {
            int p = arr[i].idx_swapped - arr[i].orig_idx - 1;
            swaps[p] += 1;
        }
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (int idx = left; idx <= right; idx++) {
        arr[idx] = temp[idx];
    }
}

#define DEBUG 1

void bubble_sort(int N) {
    for (int p = 0; p < N-1; p++) {
        int cnt = 0;
        for (int i = 0; i < N-p; i++) {
            if (arr[i].val > arr[i+1].val) {
                invs[arr[i+1].orig_idx] += 1;
                if (DEBUG) printf("Pass: %d, Num: %d, Idx: %d\n", p, arr[i+1].val, arr[i+1].orig_idx);
                swap(arr[i], arr[i+1]);
                cnt += 1;
            }
        }
        swaps[p] = cnt;
    }
}

#define MODE 1

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;

    while (t--) {
        int N, T, k;
        cin >> N >> T >> k;

        arr.clear();
        arr.resize(N);
        temp.clear();
        temp.resize(N);
        invs.clear();
        invs.assign(N, 0);
        swaps.clear();
        swaps.assign(N-1, 0);

        for (int i = 0; i < N; i++) {
            cin >> arr[i].val;
            arr[i].orig_idx = i;
            arr[i].idx_swapped = -1;
        }

        if (MODE == 0) merge_sort(0, N-1);
        if (MODE == 1) bubble_sort(N);

        llint tot_swaps = 0;
        for (int i = 0; i < N; i++) {
            cout << invs[i] << (i == N - 1 ? '\n' : ' ');
            tot_swaps += invs[i];
        }

        if (T == 1) cout << tot_swaps << endl;

        if (T == 2) {
            for (int p = 0; p < N-1; p++) {
                cout << swaps[p] << (p == N - 2 ? '\n': ' ');
            }
        }
    }

    return 0;
}
