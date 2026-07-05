#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
    return;
}
const int N = 3e4+4;
int qm[N],n,hm[N];
int a[N];
int p0;
bool is[N];
/*
int query(int l,int r){
    cout << l << " " << r << endl;
    fflush(stdout);
    int x;
    cin >> x;
    return x;
}
*/
std::vector<int> perm(int nn){
    n = nn;
    for(int i = 0;i <= n;i++){
        is[i] = 1;
        qm[i] = hm[i] = 0;
        a[i] = 0;
    }
    p0 = 0;
    bool fl=1,fr=1;
    for(int len = n-1;len >= 1;len--){
        if(fl && (!p0 || n-len+1 <= p0)){
            qm[n-len] = query(n-len,n-1);
        }
        if(fl && !qm[n-len]){
            p0 = n-len;
            fl = 0;
        }
        if(fr && (!p0 || len >= p0)){
            hm[len+1] = query(0,len-1);
        }
        if(fr && !hm[len+1]){
            p0 = len+1;
            fr = 0;
        }
    }
    int ma = n-1;
    int x = 1,y = n;
    for(int i = 1;i <= n+n;i++){
        if(x > y){
            break;
        }
        if(qm[x] >= hm[y]){
            if(is[qm[x]]){
                a[x] = qm[x];
            }
            else{
                while(!is[ma]){
                    ma--;
                }
                a[x] = ma;
            }
            is[a[x]] = 0;
            x++;
        }
        else{
            if(is[hm[y]]){
                a[y] = hm[y];
            }
            else{
                while(!is[ma]){
                    ma--;
                }
                a[y] = ma;
            }
            is[a[y]] = 0;
            y--;
        }
    }
    vector<int>ans;
    for(int i = 1;i <= n;i++){
        ans.push_back(a[i]);
    }
    return ans;
}
/*
int main(){
    int c,t;
    cin >> c >> t;
    while(t--){
        int nn;
        cin >> nn;
        vector<int>out = perm(nn);
        for(auto i:out){
            cout << i << " ";
        }
        cout << endl;
    }
}
*/
