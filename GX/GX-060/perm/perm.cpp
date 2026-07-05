#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int case_id;

void init(int c, int t){
    case_id = c;
}

vector<int> case_small(int n){
    vector<int> res(n, -1);

    //First step: query single point
    int low = 0, high = n - 1;
    while (low < high){
        int mid = (low + high) / 2;
        if (query(low, mid) == 0) low = mid + 1;
        else if (query(mid + 1, high) == 0) high = mid;
    }
    res[low] = 0;

    //Second step: find greater mex
    int curr_l = low, curr_r = low, curr_mex = 1;
    while (0 < curr_l || curr_r < n - 1){
        bool next_loop = false;

        for (int i = curr_l - 1; i >= 0; i--){
            int mex = query(i, curr_r);
            if (mex > curr_mex){
                for (int j = i; j <= curr_r; j++){
                    if (res[j] == -1){
                        res[j] = curr_mex;
                        curr_mex++;
                    }
                    if (curr_mex == mex) break;
                }

                curr_l = i;
                next_loop = true;
                break;
            }
        }
        if (next_loop) continue;

        for (int i = curr_r + 1; i < n; i++){
            int mex = query(curr_l, i);
            if (mex > curr_mex){
                for (int j = i; j >= curr_l; j--){
                    if (res[j] == -1){
                        res[j] = curr_mex;
                        curr_mex++;
                    }
                    if (curr_mex == mex) break;
                }

                curr_r = i;
                break;
            }
        }
    }

    return res;
}

vector<int> case_A(int n){
    vector<int> res(n, -1);
    vector<int> cands;
    res[0] = 0;

    int curr_mex = 1;
    for (int i = 1; i < n; i++){
        cands.push_back(i);

        int mex = query(0, i);
        if (mex > curr_mex){
            while (!cands.empty() && curr_mex != mex){
                int pos = cands.back();
                cands.pop_back();
                res[pos] = curr_mex;
                curr_mex++;
            }
        }
    }

    return res;
}

vector<int> case_B(int n){
    vector<int> res(n, -1);

    //First step: query single point
    int low = 0, high = n - 1;
    while (low < high){
        int mid = (low + high) / 2;
        if (query(low, mid) == 0) low = mid + 1;
        else if (query(mid + 1, high) == 0) high = mid;
    }
    res[low] = 0;

    //Second step: find next mex
    int curr_l = low, curr_r = low, curr_mex = 1;
    bool dir = true;
    while (0 < curr_l || curr_r < n - 1){
        if (dir){
            if (curr_l <= 0){
                dir = false;
                continue;
            }

            int left_mex = query(curr_l - 1, curr_r);
            if (left_mex == curr_mex){
                dir = false;
                continue;
            }

            res[curr_l - 1] = curr_mex;
            curr_mex = left_mex;
            curr_l--;
        }
        else {
            if (curr_r >= n - 1){
                dir = true;
                continue;
            }

            int right_mex = query(curr_l, curr_r + 1);
            if (right_mex == curr_mex){
                dir = true;
                continue;
            }

            res[curr_r + 1] = curr_mex;
            curr_mex = right_mex;
            curr_r++;
        }
    }

    return res;
}

vector<int> perm(int n){
    if (9 <= case_id && case_id <= 10) return case_A(n);
    if (11 <= case_id && case_id <= 12) return case_B(n);
    return case_small(n);
}
