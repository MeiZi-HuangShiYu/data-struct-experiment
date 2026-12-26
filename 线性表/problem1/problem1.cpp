#include <iostream>
using namespace std;

int findMedian(int A[], int B[], int n) {
    int s1 = 0, d1 = n - 1;
    int s2 = 0, d2 = n - 1;

    while (s1 != d1 || s2 != d2) {
        int m1 = (s1 + d1) / 2;
        int m2 = (s2 + d2) / 2;

        if (A[m1] == B[m2])
            return A[m1];

        if (A[m1] < B[m2]) {
            if ((s1 + d1) % 2 == 0) {
                s1 = m1;
                d2 = m2;
            }
            else {
                s1 = m1 + 1;
                d2 = m2;
            }
        }
        else {
            if ((s1 + d1) % 2 == 0) {
                d1 = m1;
                s2 = m2;
            }
            else {
                d1 = m1;
                s2 = m2 + 1;
            }
        }
    }

    return A[s1] < B[s2] ? A[s1] : B[s2];
}

int main() {
    int A[100000], B[100000];
    int n;
    for (int i = 0;i < 3;i++)
    {
        cin >> n;

        for (int i = 0; i < n; i++)
            cin >> A[i];
        for (int i = 0; i < n; i++)
            cin >> B[i];

        cout << findMedian(A, B, n) << endl;
    }
    return 0;
}