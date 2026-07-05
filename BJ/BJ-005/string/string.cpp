#include <iostream>
#include <string>
#include <algorithm>
#include <queue>
#include <vector>
#include <utility>
using namespace std;
typedef pair <int,int> pii;
const int MAXN = 205,MAXK = 3005,MAXLIM = 80;
const short inf = 10000;
int C,T,n,K,to[MAXN],val1[MAXN],val2[MAXN],ansval[MAXN];
short f[MAXK][MAXN][MAXLIM][2],pre[MAXK][MAXN][MAXLIM][2][5];
bool vis[MAXN],anss[MAXK];
string s;
priority_queue < pii,vector <pii>,greater <pii> > q;
inline bool chkmn(short& x,short y){
    if(x > y){
        x = y;
        return 1;
    }
    return 0;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> C >> T;
    while(T--){
        cin >> n >> K >> s;
        s = ' ' + s;
        int LIM = 0;
        while((LIM * (LIM + 1) >> 1) <= K){
            LIM++;
        }
        for(int i = 1;i <= n + 1;i++){
            string t = " ";
            to[i] = min(n,i) + 1;
            val1[i] = val2[i] = 0;
            for(int j = 1;j <= min(n,i);j++){
                if(j == i){
                    t += (s[j] == '0' ? '1' : '0');
                }
                else{
                    t += s[j];
                }
            }
            for(int j = 1;j <= min(n,i);j++){
                if(i == n + 1 && j == 1){
                    val2[i] += n - 1;
                    continue;
                }
                int typ = 0,ps = 0;
                for(int k = j;k <= min(n,i);k++){
                    if(t[k] < s[k - j + 1]){
                        typ = -1;
                        break;
                    }
                    if(t[k] > s[k - j + 1]){
                        typ = 1;
                        ps = k;
                        break;
                    }
                }
                if(!typ){
                    to[i] = j;
                    break;
                }
                if(typ == -1){
                    val1[i]++;
                    val2[i] -= j;
                }
                else{
                    val2[i] += ps - j;
                }
            }
            val2[i] += val1[i] * to[i];
        }
        for(int i = 1;i <= n;i++){
            string t = " ";
            ansval[i] = 0;
            for(int j = 1;j <= i;j++){
                t += s[j];
            }
            for(int j = 1;j <= i;j++){
                if(i == n && j == 1){
                    ansval[i] += n - 1;
                    continue;
                }
                int typ = 0;
                for(int k = j;k <= i;k++){
                    if(typ == 0){
                        if(t[k] < s[k - j + 1]){
                            typ = -1;
                        }
                        else if(t[k] > s[k - j +1]){
                            typ = 1;
                        }
                    }
                    if(typ != 1){
                        ansval[i]++;
                    }
                }
            }
        }
        for(int i = 0;i <= K;i++){
            for(int j = 0;j <= n;j++){
                for(int k = 0;k <= LIM;k++){
                    for(int o = 0;o < 2;o++){
                        f[i][j][k][o] = inf;
                    }
                }
            }
        }
        f[0][0][0][0] = 1;
        short ans = inf;
        int ans0 = 0,ans1 = 0,ans2 = 0,ans3 = 0;
        for(int i = 0;i <= K;i++){
            for(int k = 0;k <= LIM;k++){
                for(int o = 0;o < 2;o++){
                    for(int j = 0;j <= n;j++){
                        vis[j] = 0;
                        q.push({f[i][j][k][o],j});
                    }
                    while(q.size()){
                        int j = q.top().second;
                        q.pop();
                        if(vis[j]){
                            continue;
                        }
                        vis[j] = 1;
                        if(o && i + ansval[j] + j * k == K){
                            if(chkmn(ans,f[i][j][k][o] + j - 1)){
                                ans0 = i;
                                ans1 = j;
                                ans2 = k;
                                ans3 = o;
                            }
                        }
                        if(j < n){
                            int tmpo = (o | (j + 1 == n));
                            if(chkmn(f[i][j + 1][k][tmpo],f[i][j][k][o])){
                                pre[i][j + 1][k][tmpo][0] = i;
                                pre[i][j + 1][k][tmpo][1] = j;
                                pre[i][j + 1][k][tmpo][2] = k;
                                pre[i][j + 1][k][tmpo][3] = o;
                                pre[i][j + 1][k][tmpo][4] = s[j + 1] - '0';
                                if(o == tmpo){
                                    q.push({f[i][j + 1][k][tmpo],j + 1});
                                }
                            }
                        }
                        int tmpi = i + (to[j + 1] - 1) * k + val2[j + 1];
                        int tmpj = min(n,j + 1) - to[j + 1] + 1;
                        int tmpk = k + val1[j + 1];
                        if(tmpi <= K && tmpk <= LIM){
                            if(chkmn(f[tmpi][tmpj][tmpk][o],f[i][j][k][o] + to[j + 1] - 1)){
                                pre[tmpi][tmpj][tmpk][o][0] = i;
                                pre[tmpi][tmpj][tmpk][o][1] = j;
                                pre[tmpi][tmpj][tmpk][o][2] = k;
                                pre[tmpi][tmpj][tmpk][o][3] = o;
                                pre[tmpi][tmpj][tmpk][o][4] = ((j < n) ? !(s[j + 1] - '0') : -1);
                                if(tmpi == i && tmpk == k){
                                    q.push({f[tmpi][tmpj][tmpk][o],tmpj});
                                }
                            }
                        }
                    }
                }
            }
        }
        if(ans > K + n){
            cout << "Impossible\n";
            continue;
        }
        int top = 0;
        while(ans0 || ans1 || ans2 || ans3){
            if(pre[ans0][ans1][ans2][ans3][4] != -1){
                anss[++top] = pre[ans0][ans1][ans2][ans3][4];
            }
            int tmp0 = ans0,tmp1 = ans1,tmp2 = ans2,tmp3 = ans3;
            ans0 = pre[tmp0][tmp1][tmp2][tmp3][0];
            ans1 = pre[tmp0][tmp1][tmp2][tmp3][1];
            ans2 = pre[tmp0][tmp1][tmp2][tmp3][2];
            ans3 = pre[tmp0][tmp1][tmp2][tmp3][3];
        }
        for(int i = top;i;i--){
            cout << anss[i];
        }
        cout << '\n';
    }
    return 0;
}
