#include "perm.h"
using namespace std;
#include<bits/stdc++.h>

void init(int c, int t) {
    return;
}

const int N = 1e2 + 86;
int ques[N][N];
deque<int> vec;
vector<int> ans;

inline int check(int l  , int r){
    for(int i = 0; ; i++){
        for(int j = l;j <= r;j ++){
            if(vec[j] == i) goto nxt;
        }
        return i;
        nxt:
        continue;
    }
    return - 1;
}

vector<int> perm(int n) {
    if(n > 100){
        for(int i = 0;i < n;i++){
            ans.push_back(i);
        }
        return ans;
    }
    // first , get all answers
    for(int i = 0;i < n;i++){
        for(int j = i;j < n ;j++){
            ques[i][j] = query(i, j);
        }
    }
    int l = ques[1][n - 1];
    int r = ques[0][n - 2];
    vec.clear() , ans.clear();
    for(int i = 0;i < n;i++){
        if(i == l || i == r) continue;
        vec.push_back(i);
    }
    do{
        vec.push_front(l);
        vec.push_back(r);
        for(int i = 0;i < n;i++){
            for(int j = i;j < n;j++){
                if(check(i , j) != ques[i][j]) goto end;
            }
        }

        while(!vec.empty()){
            ans.push_back(vec.front());
            vec.pop_front();
        }
        return ans;

        end:
        vec.pop_back();
        vec.pop_front();
    }while(next_permutation(vec.begin() , vec.end()));
    return ans;
}
