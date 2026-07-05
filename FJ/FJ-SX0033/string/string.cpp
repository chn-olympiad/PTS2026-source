#include <bits/stdc++.h>
using namespace std;
namespace subtask1{
    const int N = 15;
    int n,k,sum;
    void main(){
        cin >> n >> k; sum = 0;
        for (int i = 1;i <= n;++i){
            char ch; cin >> ch;
            sum = sum * 2 + (ch - '0');
        }
        //cout << sum << endl;
        for (int i = n;i <= 15;++i){
            for (int msk = 0;msk < (1 << i);++msk){
                int tmpk = 0,flag = 0;
                for (int l = 0;l < i;++l){
                    for (int r = l;r < i;++r){
                        int val = ((msk % (1 << r + 1)) >> l);
                        int tmpsum = sum;
                        if (r - l + 1 > n) tmpsum = (sum << (r - l + 1 - n));
                        if (n > r - l + 1) val = (val << (n - (r - l + 1)));
                        if (val < tmpsum || (val == tmpsum && r - l + 1 < n)) ++tmpk;
                        if (val == tmpsum && r - l + 1 == n) flag = 1;
                    }
                }
                if (tmpk == k && flag){
                    for (int j = i - 1;j >= 0;--j){
                        cout << (msk >> j & 1);
                    } cout << endl;
                    return ;
                }
            }
        } cout << "Impossible" << endl;
    }
}
int T;
namespace subtask2{
    int n,k,p;
    string s;
    int f[2005],val[2005];
    void main(){
        ++T;
        cin >> n >> k;
        cin >> s;
        memset(f,0x3f,sizeof(f));
        memset(val,0,sizeof(val));
        f[0] = 0;
        for (int i = 1;i <= k;++i){
            if (i < n) val[i + 1] = i * (i + 1) / 2;
            if (i >= n) val[i + 1] = (i + i - n + 2) * (n - 1) / 2;
        }

        //cout << val[2] << " " << val[5] << endl;

        for (int i = 2;i <= k + 1;++i)
            for (int j = val[i];j <= k;++j)
                f[j] = min(f[j],f[j - val[i]] + i);
        
        int resi = 0,resj = 0,res = 0x3f3f3f3f;

        for (int i = n;i <= k;++i){
            if (val[i + 1] > k) break;
            if (i + f[k - val[i + 1]] <= res){
                res = i + f[k - val[i + 1]];
                resi = i,resj = k - val[i + 1];
            }
        }
        if (res == 0x3f3f3f3f){cout << "Impossible" << endl; return ;}
        for (int i = 1;i <= resi;++i) cout << 0;
        for (int i = 2;i <= k + 1;++i){
            while (resj >= val[i] && f[resj] == f[resj- val[i]] + i){
                cout << 1;
                for (int j = 1;j < i;++j) cout << 0;
                resj -= val[i];
            }
        }
        cout << endl;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    ios :: sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int c,t; cin >> c >> t;
    while (t--){
        if (c <= 3) subtask1 :: main();
        if ((c >= 4 && c <= 6)) subtask2 :: main();
        //if (c >= 7 && c <= 9) subtask3 :: main();
    }
    return 0;
}
/*
4 1
46 964
0000000000000000000000000000000000000000000000
*/