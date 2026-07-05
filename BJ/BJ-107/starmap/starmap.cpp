#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define MAXN 505
int id;
void init(int c, int t) {
    id = c;
    return;
}
bool lin[MAXN][MAXN];
vector<int> ok;
vector<int> caozuoji;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) lin[i][j] = 0;
    for(int i = 0; i < m; i++){
        lin[u[i]][v[i]] = lin[v[i]][u[i]] = 1;
    }
    if(k == 2){
        report(n * (n-1) / 2);
        for(int i = 1; i <= n; i++){
            for(int j = i+1; j <= n; j++){
                vector<int> ans;
                if(lin[i][j] == 0) ans.push_back(i),ans.push_back(j),invert(ans);
            }
        }
    }else if(id == 1 || id == 2 || id == 3 || id == 4){
        int now = ok.size(); for(int i = 0; i < now; i++) ok.pop_back();
        now = caozuoji.size(); for(int i = 0; i < now; i++) caozuoji.pop_back();
        for(int i = 0; i < (1 << n); i++){
            int tmp = 0;
            for(int j = 0; j < n; j++){
                if(i & (1 << j)) tmp++;
            }
            if(tmp == k) ok.push_back(i);
        }
        int ansmax = m,ting = 0,ansnow = m;
        for(int i = 1; i <= p; i++){
            int maxnbu = -100000,ciopt;
            for(int opt : ok){
                int a[505];
                for(int j = 1; j <= n; j++){
                    if(opt & (1 << (j-1))) a[j] = 1;
                    else a[j] = 0;
                }
                int bu = 0;
                for(int j = 1; j <= n; j++){
                    for(int jj = j+1; jj <= n; jj++){
                        if(a[j] && a[jj]){if(lin[j][jj]) bu--; else bu++;}
                    }
                }
                if(bu > maxnbu) maxnbu = bu,ciopt = opt;
                if(maxnbu == k * (k-1) / 2) break;
            }
            caozuoji.push_back(ciopt);
            int a[505];
            for(int j = 1; j <= n; j++){
                if(ciopt & (1 << (j-1))) a[j] = 1;
                else a[j] = 0;
            }
            for(int j = 1; j <= n; j++){
                for(int jj = j+1; jj <= n; jj++){
                    if(a[j] && a[jj]) lin[j][jj] = 1 - lin[j][jj];
                }
            }
            ansnow = ansnow + maxnbu;
            if(ansnow > ansmax) ansmax = ansnow,ting = i;
        }
        report(ansmax);
        for(int i = 0; i < ting; i++){
            vector<int> ans;
            for(int j = 1; j <= n; j++){
                if(caozuoji[i] & (1 << (j-1))) ans.push_back(j);
            }
            invert(ans);
        }
    }else if(k == 3){
        int now = ok.size(); for(int i = 0; i < now; i++) ok.pop_back();
        now = caozuoji.size(); for(int i = 0; i < now; i++) caozuoji.pop_back();
        for(int i = 1; i <= n; i++){
            for(int j = i+1; j <= n; j++){
                for(int jj = j+1; jj <= n; jj++){
                    ok.push_back(i + j * 1000 + jj * 1000000);
                }
            }
        }
        int ansmax = m,ting = 0,ansnow = m;
        for(int i = 1; i <= p; i++){
            int maxnbu = -100000,ciopt;
            for(int vv : ok){
                int bu = 0;
                int cao1 = vv % 1000; 
                int cao2 = (vv / 1000) % 1000;
                int cao3 = (vv / 1000000) % 1000;
                if(lin[cao1][cao2]) bu--; else bu++;
                if(lin[cao1][cao3]) bu--; else bu++;
                if(lin[cao2][cao3]) bu--; else bu++;
                if(bu > maxnbu) maxnbu = bu,ciopt = vv;
                if(maxnbu == 3) break;
            }
            caozuoji.push_back(ciopt);
            int cao1 = ciopt % 1000; 
            int cao2 = (ciopt / 1000) % 1000;
            int cao3 = (ciopt / 1000000) % 1000;
            lin[cao1][cao2] = 1 - lin[cao1][cao2];
            lin[cao1][cao3] = 1 - lin[cao1][cao3];
            lin[cao2][cao3] = 1 - lin[cao2][cao3];
            ansnow = ansnow + maxnbu;
            if(ansnow > ansmax) ansmax = ansnow,ting = i;
            else break;
        }
        report(ansmax);
        for(int i = 0; i < ting; i++){
            vector<int> ans;
            int vv = caozuoji[i];
            int cao1 = vv % 1000; 
            int cao2 = (vv / 1000) % 1000;
            int cao3 = (vv / 1000000) % 1000;
            ans.push_back(cao1);
            ans.push_back(cao2);
            ans.push_back(cao3);
            invert(ans);
        }
    }
}
