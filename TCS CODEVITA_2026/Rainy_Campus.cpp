
#include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N,P,M;
    if (!(cin>>N>>P>>M))return 0;
    if (M<=1) {
        cout<<0;
        return 0;
    }
    vector<vector<int>>departures(N+1,vector<int>(M-1,0));
    vector<vector<int>> arrivals(N+1,vector<int>(M-1,0));
    for (int p=0; p<P;++p) {
        int current_building =0;
        for (int period=0; period<M; ++period) {
            int b;
            cin>>b;

            if (b==0) continue;

            if (current_building== 0) {
                current_building= b;
            }
            else if (b !=current_building) {
                int transition_idx = period - 1;

                departures[current_building][transition_idx]++;
                arrivals[b][transition_idx]++;

                current_building=b;
            }
        }
    }

    int total_umbrellas = 0;

    for (int b = 1; b <= N; ++b) {
        int max_needed = 0;
        int cum_departures = 0;
        int prev_cum_arrivals = 0;

        for (int t = 0; t < M - 1; ++t) {
            cum_departures += departures[b][t];

            int net_needed = cum_departures - prev_cum_arrivals;

            if (net_needed > max_needed) {
                max_needed = net_needed;
            }

            prev_cum_arrivals += arrivals[b][t];
        }
        total_umbrellas += max_needed;
    }
    cout << total_umbrellas;
    return 0;
}
