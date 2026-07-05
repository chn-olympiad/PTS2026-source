#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t){

}

std::vector<int> perm(int n){
    vector<int> Ans;
    for(int i=0;i<n;i++) Ans.push_back(0);
    vector<int> s1, s2;
    for(int i=0;i<=n;i++) s1.push_back(0), s2.push_back(0);
    int pos;
    for(int i=n-2;i>=0;i--){
        int R = query(0, i);
        if(R == 0) {
            pos = i+1;
            break;
        }
        s1[i] = R;
    }
    for(int i=1;i<=pos;i++){
        s2[i] = query(i, n-1);
    }
    s1[n-1] = n;
    s2[0] = n;

    //for(int i=0;i<n;i++) Ans[i] = s1[i];
    //for(int i=0;i<n;i++) Ans.push_back(s2[i]);
    //return Ans;

    int L = pos, R = pos;
    vector<int> st;
    int sttop = 0;
    for(int i=0;i<=n;i++) st.push_back(0);
    Ans[pos] = 0;
    for(int s=1;s<n;s++){
        if(min(s1[R], s2[L]) > s){
            Ans[st[sttop]] = s;
            sttop--;
            continue;
        }
        if(s1[R] <= s){
            R++;
            while(min(s1[R], s2[L]) <= s) {
                st[++sttop] = R;
                R++;
            }
            Ans[R] = s;
        }
        else {
            L--;
            while(min(s1[R], s2[L]) <= s){
                st[++sttop] = L;
                L--;
            }
            Ans[L] = s;
        }
    }

    return Ans;
}

/*

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

*/