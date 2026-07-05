#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
using namespace std;
/*

g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

*/

int in[500010];
int fa[510];

int find(int x){
    if(fa[x]==x) return fa[x];
    fa[x] = find(fa[x]);
    return fa[x];
}
int h[510][510];
pair<int,int> P[510];
mt19937 rd(time(0));

void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    if(k!=3){
        for (int x=1;x<=n;x++) for (int y=1;y<=n;y++) h[x][y] = 0;
        for (int i=0;i<m;i++){
            h[u[i]][v[i]] = 1;
        }
        double T = 30000,down = 0.9996;
        vector<int> cur;
        vector<vector<int> > todo;
        int final = 0;
        int CC = m;
        while(T>0.00001){
            final = max(final,CC);

            vector<int> Q;
            for (int i=1;i<=n;i++) P[i] = {rd(),i};
            sort(P+1,P+n+1);
            for (int i=1;i<=k;i++) Q.push_back(P[i].second);
            int nxt = CC;
            for (auto i : Q){
                for (auto j : Q){
                    if(i<j) nxt -= (h[i][j]? 1:-1),h[i][j] ^= 1;
                }
            }
            if(nxt>CC){
                CC = nxt;
            }
            else{
                double qaq = rd()%1000000000*1.0/1000000000;
                if(qaq<=exp((nxt-CC)/T)){
                    CC = nxt;
                }
                else{
                    for (auto i : Q){
                        for (auto j : Q){
                            if(i<j) h[i][j] ^= 1;
                        }
                    }
                }
            }
            T *= down;
        }
        report(final);
        return;
    }

    for (int i=1;i<=n;i++) for (int j=1;j<=n;j++) h[i][j] = 0;
    for (int i=0;i<m;i++){
        h[u[i]][v[i]] = 1;
    }
    --k;
    for (int i=1;i<=n;i++) in[i] = 0;
    for (int i=0;i<m;i++) in[u[i]]++,in[v[i]]++;
    for (int i=0;i<=n;i++) fa[i] = i;
    for (int i=0;i<n;i++){
        for (int j=0;j<=i&&j<=k;j++){
            if((i-j)+(k-j)<n){
                int a = i,b = (i-j)+(k-j);
                fa[find(a)] = find(b);
            }
        }
    }
    int ans = 0;
    for (int i=1;i<=n;i++){
        for (int y=n-1;y>=0;y--){
            if(find(in[i])==find(y)){
                ans += y;
                break;
            }
        }
    }
    report(ans/2);
//    while(1){
//            int Q = 0;
//        for (int i=1;i<=n;i++){
//            int a = 0,b = 0,c = 0;
//            for (int j=1;j<=n;j++){
//                if(h[min(i,j)][max(i,j)]==0&&i!=j){
//                    if(a==0) a = j;
//                    else{
//                        b = j;
//                        c = i;
//                        if(a>b) swap(a,b);
//                        if(b>c) swap(a,c);
//                        if(a>b) swap(a,b);
//
//                        invert({a,b,c});
//                        ++Q;
//                        //cout << i << " " << a << " " << b << "\n";
//                        h[a][b] ^= 1;
//                        h[b][c] ^= 1;
//                        h[a][c] ^= 1;
//                        a = b = 0;
//                    }
//                }
//            }
//        }
//        if(Q==0) break;
//    }

//    for (int i=1;i<=n;i++){
//        int a = 0,b = 0;
//        for (int j=i+1;j<=n;j++){
//            if(h[i][j]==0){
//                if(a==0) a = j;
//                else{
//                    b = j;
//                    invert({i,a,b});
//                    //cout << i << " " << a << " " << b << "\n";
//                    h[i][a] ^= 1;
//                    h[i][b] ^= 1;
//                    h[a][b] ^= 1;
//                    a = b = 0;
//                }
//            }
//        }
//    }
//    int a = 0,b = 0;
//    for (int i=1;i<n;i++){
//        if(h[i][n]==0){
//            if(a==0) a = i;
//            else{
//                b = i;
//                invert({a,b,n});
//                h[a][n] ^= 1;
//                h[a][b] ^= 1;
//                h[b][n] ^= 1;
//                a = b = 0;
//            }
//        }
//    }
//    for (int i=1;i<=n;i++){
//        for (int j=1;j<=n;j++){
//
//        }
//    }
}

