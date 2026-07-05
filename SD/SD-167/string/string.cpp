#include<bits/stdc++.h>
using namespace std;
int c,t,n,kk,len,cnt;
bitset <209> s,b;
bool p;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->ios::sync_with_stdio(0);
    cin >> c >> t;
    while(t--){
        cin >> n >> kk;
        while((len * (len + 1) >> 1) < kk)len++;
        cin >> s;
        for(;len <= 15;len++){
            for(int i = 0;i < (1 << (len - n));i++){
                for(int l = 0;l <= len - n;l++){
                    for(int j = 1;j <= l;j++){
                        b[i] = ((i >> (j - 1)) & 1);
                    }
                    for(int j = l + 1;j <= l + n;j++){
                        b[i] = s[j - l];
                    }
                    for(int j = l + n + 1;j <= len;j++){
                        b[i] = ((i >> (j - n - 1)) & 1);
                    }
                    for(int k = 1;k <= len;k++){
                        for(int j = k;j <= len;j++){
                            p = 1,cnt = 0;
                            for(int t1 = k,t2 = 1;t1 <= j && t2 <= len;t1++,t2++){
                                if(s[t1] > s[t2]){
                                    p = 0;
                                    break;
                                }
                            }
                            if(p){
                                cnt++;
                                
                            }
                        }
                    }
                    if(cnt == kk){
                        for(int ii = 1;ii <= len;ii++){
                            cout << s[ii];
                        }
                        goto nxt;
                    }
                }
            }
        }
        cout << "Impossible";
        nxt:;
        cout << '\n';
    }
    return 0;
}
