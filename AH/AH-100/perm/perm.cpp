#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

struct PNumber {
    int minX;
    bool queding = false;
};

void init(int c, int t) {
    return;
}

vector<int> perm(int n) {
    vector<PNumber> nums(n);
    set<int> guessed;
    vector<int> result(n);
    nums[0].minX = query(1,n-1);
    nums[0].queding = true;
    guessed.insert(nums[0].minX);
    nums[n-1].minX = query(0, n-2);
    nums[n-1].queding = true;
    guessed.insert(nums[n-1].minX);

    for(int i=2;i<n;i++) {
        if (nums[i-2].minX != 0) nums[i-1].minX = query(i,n-1);
        else nums[i-1].minX = 0;
    }
    for(int i=1;i<n-1;i++) {
        if(nums[i].minX < nums[i-1].minX) nums[i].queding = true;
        guessed.insert(nums[i].minX);
    }
    for(int i=n-3;i>=0;i--) {
        if (nums[i+1].minX == 0 && nums[i+1].queding) break;
        int valu = query(0,i);
        nums[i+1].minX = max(valu, nums[i+1].minX);
        if(valu == 0) break;
    }
    for(int i=n-2;i>=1;i--) {
        if(nums[i].minX < nums[i+1].minX) nums[i].queding = true;
        guessed.insert(nums[i].minX);
    }

    for(int i=0;i<n;i++) {
        if(nums[i].queding) result[i] = nums[i].minX;
        else {
            int guess = nums[i].minX;
            while(guessed.count(guess) > 0) {
                guess++;
            }
            guessed.insert(guess);
            result[i] = guess;
        }
    }

    return result;
}
