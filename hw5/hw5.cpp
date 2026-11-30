// 15086 - RedCapeFlyingCat Lines Up the Penguins
#include <iostream>
#include <vector>
using namespace std;

#define llint long long

struct Element{
    int val;
    int orig_idx;
};

vector<Element> arr;
vector<Element> temp;
vector<int> invs;    // Stores the number of elements to the left that are strictly greater

// Merge sort function to count inversions for each element in O(N logN)
void merge_sort(int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    merge_sort(left, mid);
    merge_sort(mid + 1, right);

    int i = left;       // Pointer for left sub-array [left, mid]
    int j = mid + 1;    // Pointer for right sub-array [mid + 1, right]
    int k = left;       // Pointer for temporary merged array

    while (i <= mid && j <= right) {
        // Equal elements do NOT count as inversions
        if (arr[i].val > arr[j].val) {
            // Since the left sub-array is sorted, all remaining elemnts from i to mid
            // are strictly greater than arr[j].val and appear before arr[j]
            invs[arr[j].orig_idx] += (mid - i + 1);
            temp[k++] = arr[j++];
        } else {
            temp[k++] = arr[i++];
        }

    }
    // Put in the rest of the elements in left array
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    // Put in the rest of the elements in right array
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    // Copy back from temp to arr
    for (int idx = left; idx <= right; idx++) {
        arr[idx] = temp[idx];
    }
}

int main() {
    // Fast I/O for large N (up to 5 * 10^5)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // -- Input --
    int N;
    cin >> N;
    
    arr.resize(N);
    temp.resize(N);
    invs.assign(N, 0);
    
    for (int i = 0; i < N; i++) {
        cin >> arr[i].val;
        arr[i].orig_idx = i;
    }

    // -- Process --
    // Perform Merge Sort to compute inversion counts
    merge_sort(0, N - 1);

    // -- Output --
    // Line1
    llint tot_swaps = 0;
    for (int i = 0; i < N; i++) {
        cout << invs[i] << (i == N - 1 ? "\n" : " ");
        tot_swaps += invs[i];
    }

    // Line2
    cout << tot_swaps << endl;

    return 0;
}
