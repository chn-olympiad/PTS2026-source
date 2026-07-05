#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t){
    ;
}

const int N = 510;
int d[N], mp[N][N], K, to[N];

vector<vector<int> > sk;
map<vector<int> ,bool> xx;

void work(int A,int B,int D,int C){
    vector<int> rr;
    int now = 1;
    for(int i = 1; i <= K-2; i++){
        while(now == A || now == B || now == C || now == D){
            ++now;
        }
        rr.push_back(now);
        ++now;
    }
    vector<int> s1, s2;
    s1 = rr;
    sort(s1.begin(),s1.end());
    s1.push_back(A);
    s1.push_back(B);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back();
    s1.pop_back();    
    s1.push_back(B);
    s1.push_back(C);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back();
    s1.pop_back();   
    
    s1.push_back(C);
    s1.push_back(D);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back();
    s1.pop_back();

    
    s1.push_back(D);
    s1.push_back(A);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back();
    s1.pop_back();                                                                                                                            
}

void work(int A,int B,int C){
    vector<int> rr;
    int now = 1;
    for(int i = 1; i <= K-1; i++){
        while(now == A || now == B || now == C){
            ++now;
        }
        rr.push_back(now);
        ++now;
    }
    vector<int> s1, s2;
    s1 = rr;
    sort(s1.begin(),s1.end());
    s1.push_back(A);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back();    
    s1.push_back(C);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back();

    for(auto v : rr){
        s1.clear();
        s1.push_back(B);
        for(auto x : rr){
            if(x == v) continue;
            s1.push_back(x);
        }
        s1.push_back(A);
        s2 = s1;
        sort(s2.begin(),s2.end());
        xx[s2] ^= 1;
        s1.pop_back();    
        s1.push_back(C);
        s2 = s1;
        sort(s2.begin(),s2.end());
        xx[s2] ^= 1;
        s1.pop_back();
    }                                                                                                                 
}

void work2(int A,int B,int C){
    vector<int> rr;
    int now = 1;
    for(int i = 1; i <= K-1; i++){
        while(now == A || now == B || now == C){
            ++now;
        }
        rr.push_back(to[now]);
        ++now;
    }
    vector<int> s1, s2;
    s1 = rr;
    sort(s1.begin(),s1.end());
    s1.push_back(to[A]);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back(); 
    s1.push_back(to[B]);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back(); 
    s1.push_back(to[C]);
    s2 = s1;
    sort(s2.begin(),s2.end());
    xx[s2] ^= 1;
    s1.pop_back();                                                                                                       
}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    K = k;
    for(int i = 1; i <= n; i++) d[i] = 0;
    for(int i = 1; i <= n; i++)
    for(int j = 1; j <= n; j++) mp[i][j] = 0;
    int ans = n*(n-1)/2;
    for(int i = 0; i < m; i++){
        d[u[i]]++;
        d[v[i]]++;
        mp[u[i]][v[i]] = 1;
    }
    if(k == 2){
        report(n*(n-1)/2);
        for(int i = 1; i <= n; i++)
            for(int j = i+1; j <= n; j++)
                if(mp[i][j] == 0){
                    vector<int> s;
                    s.push_back(i);
                    s.push_back(j);
                    invert(s);
                }
        return;
    }
    if((k&1)){

        int mns = 0;
        for(int i = 1; i <= n; i++)
            mns += ((n-1-d[i])&1);
        ans -= (mns>>1);
        ans -= (mns?1:3)*((!((k*(k-1)/2)&1))&&((ans-m)&1));
    } else {
        ans -= (!((k*(k-1)/2)&1))&&((ans-m)&1);
    }
    report(ans);

    if((k&1)){
        ans = (n-1)*n/2;
        int mns = 0;
        for(int i = 1; i <= n; i++)
            mns += ((n-1-d[i])&1);
        ans -= (mns>>1);
        if(((!((k*(k-1)/2)&1))&&((ans-m)&1))){
            mp[1][2] ^= 1;
            mp[2][3] ^= 1;
            mp[1][3] ^= 1;
        }
        for(int i = 1; i <= n; i++){
            for(int j = i+1; j <= n; j++){
                if(((n-1-d[i])&1) && ((n-1-d[j])&1)){
                    mp[i][j] ^= 1;
                    d[i]^=1;
                    d[j]^=1;
                    break;
                }
            }
        }
    } else {
        for(int i = 0; i < m; i++){
            d[u[i]]++;
            d[v[i]]++;
            mp[u[i]][v[i]] = 1;
        }
        if((!((k*(k-1)/2)&1))&&((ans-m)&1)){
            mp[1][2] ^= 1;
        }
    }
    int cnt = 0;
    if(k&1){
        for(int i = 1; i <= n-3; i++){
            int sr = -1;
            for(int j = 1; j <= n; j++){
                if(i==j) continue;
                if(mp[min(i,j)][max(i,j)]) continue;
                if(sr == -1){
                    sr = j;
                } else {
                    int tor = (j==n?(sr==n-1?n-2:n-1):n);
                    mp[min(sr,i)][max(sr,i)] ^= 1;
                    mp[min(i,j)][max(i,j)] ^= 1;
                    mp[min(tor,j)][max(tor,j)] ^= 1;
                    mp[min(tor,sr)][max(tor,sr)] ^= 1;
                    work(i,sr,j,tor);
                    sr = -1;
                }
            }
        }
        if(!mp[n-2][n-1] && !mp[n-2][n] && !mp[n-1][n]){
            for(int i = 1; i <= k-1; i++) to[i] = i;
            to[k] = n-2;
            to[k+1] = n-1;
            to[k+2] = n;
            for(int i = 1; i < k; i++){
                work(i,i+1,i+2);
            }
            work(k+1,k+2,1);
            work(k+2,1,2);
        }
    }
    for(auto v: xx){
        if(v.second){
            ++cnt;
            invert(v.first);
        }
        if(cnt == p) return;
    }
    map<vector<int>, bool>().swap(xx);
    return;
}