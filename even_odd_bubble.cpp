#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

void parallel_bubble_sort(vector<int>& arr) {

    int n = arr.size();

    for (int phase = 0; phase < n; phase++) {

        // Even phase
        if (phase % 2 == 0) {

            #pragma omp parallel for
            for (int i = 0; i < n - 1; i += 2) {

                if (arr[i] > arr[i + 1]) {
                    swap(arr[i], arr[i + 1]);
                }
            }
        }

        // Odd phase
        else {

            #pragma omp parallel for
            for (int i = 1; i < n - 1; i += 2) {

                if (arr[i] > arr[i + 1]) {
                    swap(arr[i], arr[i + 1]);
                }
            }
        }
    }
}

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    parallel_bubble_sort(arr);

    cout << "Sorted Array: ";

    for (int x : arr)
        cout << x << " ";

    cout << endl;

    return 0;
}
