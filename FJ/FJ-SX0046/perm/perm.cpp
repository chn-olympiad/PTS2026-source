#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;
const int N = 1e2+10,M = 3e4+10;
int id,tmp[N][N],vis[M];
struct T{
    int num,id;
    bool operator < (T b){
        return num < b.num;
    }
}t[M];
bool ok[N][N];
vector <pair<int,int> > ve[N],out_ve[N];
vector <int> sel[N];

int tmp2[M];
bool ok2[M][M];
void init(int c,int t){
    id = c;
}
int get_zero(int n){
    int l = 0,r = n-1;
    while(l < r){
        int mid = (l+r)>>1;
        int tp = query(l,mid);
        if(id <= 8)
            tmp[l+1][mid+1] = tp;
        if(tp == 0){
            l = mid+1;
        }else{
            r = mid;
        }
    }
    return l+1;
}
void clear(int n){
    for(int i = 0;i <= n;i++)
        for(int j = 0;j <= n;j++)
            tmp[i][j] = -1,ok[i][j] = 1;
    for(int i = 0;i <= n;i++)
        ve[i].clear(),sel[i].clear(),vis[i] = 0,out_ve[i].clear();
}
void clear2(int n){
    for(int i = 0;i <= n;i++)
        tmp2[i] = 0,vis[i] = 0;
    for(int i = 0;i <= n;i++)
        for(int j = 0;j <= n;j++)
            ok2[i][j] = 0;

}
std::vector<int> perm(int n){
    vector <int> res(n,0);
    if(id <= 8)
        clear(n);
    if(id <= 8){
        int zero = get_zero(n);
        for(int i = 1;i <= n;i++)
            for(int j = i+1;j <= n;j++){
                if(zero < i || j < zero)
                    tmp[i][j] = 0;
                else if(tmp[i][j] == -1)
                    tmp[i][j] = query(i-1,j-1);
               // cout << i << ' ' << j << ' ' << tmp[i][j] <<'\n';
                out_ve[tmp[i][j]].push_back({i,j});
                for(int k = 0;k <= tmp[i][j]-1;k++){
                    ve[k].push_back({i,j});
                }
            }
        for(int i = 0;i < n;i++){
            for(auto j : ve[i]){
                int l = j.first,r = j.second;
                for(int k = 1;k < l;k++)
                    ok[i][k] = 0;
                for(int k = r+1;k <= n;k++)
                    ok[i][k] = 0;
            }
            for(auto j : out_ve[i]){
                int l = j.first,r = j.second;
                for(int k = l;k <= r;k++)
                    ok[i][k] = 0;
            }
            int num = 0;
            for(int k = 1;k <= n;k++){
                if(ok[i][k])
                    num++,sel[i].push_back(k);
            }
            t[i+1].num = num,t[i+1].id = i;
        }
        sort(t+1,t+n+1);
        for(int i = 1;i <= n;i++){
            int tm = t[i].id;
            for(int j : sel[tm]){
                //cout << tm << ' ' << j << '\n';
                if(!vis[j]){
                    vis[j] = 1,res[j-1] = tm;
                    break;
                }
            }
        }
    }else if(id <= 10){
        clear2(n);
        for(int i = 2;i <= n;i++)
            tmp2[i] = query(0,i-1);
        for(int i = 0;i < n;i++){
            int minn = 0;
            for(int j = 2;j <= n;j++){
                if(tmp2[j] > i){
                    minn = j;
                    break;
                }
            }
            if(minn == 0)
                minn = n;
            for(int j = 2;j <= minn;j++)
                ok2[i][j] = 1;

        }
        for(int i = 2;i <= n;i++){
            for(int j = 1;j <= i;j++)
                ok2[tmp2[i]][j] = 0;
        }
        for(int i = 0;i < n;i++){
            int num = 0;
            for(int k = 1;k <= n;k++){
                if(ok2[i][k])
                    num++;
            }
            t[i+1].num = num,t[i+1].id = i;
        }
        sort(t+1,t+n+1);
        vis[1] = 1;
        for(int i = 1;i <= n;i++){
            int tm = t[i].id;
            if(tm == 0)
                continue;
            for(int j = 2;j <= n;j++){
                if((!vis[j]) && ok2[tm][j]){
                    vis[j] = 1,res[j-1] = tm;
                    break;
                }
            }
        }
    }
    return res;
}
