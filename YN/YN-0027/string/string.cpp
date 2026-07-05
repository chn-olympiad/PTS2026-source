#include<bits/stdc++.h>
using namespace std;
#define For(x,y,z) for(int x = y;x <= z;x++)

using ll = long long;
const ll mod = 998244353;
inline int read(){
    int x = 0,f = 1;char ch;
    while((ch=getchar()) < '0' || ch > '9') if(ch == '-') f = -1;
    while(ch <= '9' && ch >= '0') x = (x << 3)+(x << 1)+(ch^48),ch=getchar();
    return x*f;
}

struct edr{
    int x,y,num;
    bool operator<(const edr &rhs) const{
        return num < rhs.num;
    }
};

edr dp[5005][10010];
int v[5005],c[5005];

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c=read(),t=read();
    if(c >= 4 && c <= 6){
        while(t--){
            int n=read(),k=read();
            string s;
            cin >> s;
            if((n+2)*(n-1)/2 > k){
                cout << "Impossible\n";
                continue;
            }
            For(i,1,k){
                if(i <= n-1){
                    v[i] = v[i-1]+i;
                }else{
                    v[i] = v[i-1]+n-1;
                }
            }
            // cerr << v[403] << " " << v[402] << endl;
            For(i,0,k){
                For(j,1,k){
                    dp[i][j].num = 10000010;
                }
            }
            For(i,1,k){
                For(j,1,k){
                    if(v[i] <= j && dp[i-1][j].num > dp[i][j-v[i]].num+i+1){
                       dp[i][j] = {i,j-v[i],dp[i][j-v[i]].num+i+1};
                    }else{
                        dp[i][j] = {i-1,j,dp[i-1][j].num};
                    }
                }
            }
            int xx = dp[k][k].x,yy = dp[k][k].y;
            while(xx != 0 && yy != 0){
                if(yy != dp[xx][yy].y){
                    For(i,1,xx){
                        cout << "0";
                    }
                    if(dp[xx][yy].y != 0){
                        cout << "1";
                    }
                }
                int rr = dp[xx][yy].x;
                yy = dp[xx][yy].y;
                xx = rr;
            }
            cout << "\n";
        }
    }else if(c <= 9 && c >= 7){
        while(t--){
            int n=read(),k=read();
            string s;
            cin >> s;
            if((n+2)*(n-1)/2 > k){
                cout << "Impossible\n";
                continue;
            }
            For(i,1,k){
                if(i <= n){
                    v[i] = v[i-1]+i;
                }else{
                    v[i] = v[i-1]+n;
                }
            }
            int res = 0;
            For(i,1,k){
                res = i;
                if(v[i] > k){
                    break;
                }
            }
            // cerr << res << endl;
            int rr = v[res]-k;
            For(i,1,res-n-rr){
                cout << "0";
            }
            For(i,res-n-rr+1,res){
                cout << "1";
            }
            cout << "\n";
        }
    }
    return 0;
}