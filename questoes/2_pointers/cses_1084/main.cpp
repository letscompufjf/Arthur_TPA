#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, k;
    cin >> n >> m >> k;

    vector<int> applicants(n);
    vector<int> apartments(m);
    for(int &app : applicants) cin >> app;
    for(int &apt : apartments) cin >> apt;

    sort(applicants.begin(), applicants.end());
    sort(apartments.begin(), apartments.end());

    int i = 0, j = 0;
    int res = 0;
    while(i < applicants.size() && j < apartments.size()) {
        if(applicants[i] >= apartments[j] - k && applicants[i] <= apartments[j] + k) {
            res += 1;
            i += 1;
            j += 1;
        }
        else if(applicants[i] < apartments[j] - k) 
            i++;
        else 
            j++;
    }

    cout << res << '\n';

    return 0;
}