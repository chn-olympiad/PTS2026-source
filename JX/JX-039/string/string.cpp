#include<bits/stdc++.h>
using namespace std;
const int N = 3e3 + 5;
const int INF = 0x3f3f3f3f;
int c, t, ans, sum, a[N], n, b[N], pos[N], cnt, cc[N];
string ss;
string s;
void init(){
    int num = 0, i = 1;
    while(1){
        if(num >= 3000) break;
        num += i;
        b[num] = i;
        i++;
    }
}
int check(int nn){
    int nnn = nn;
    int posr = 0;
    while(1){
        if(nnn == 0) break;
        for(int i = nnn; i >= 1; i--){
            if(b[i]){
                posr += b[i] + 1;
                nnn -= i;
                break;
            }
        }
    }
    return posr;
}
void check2(int nn){
    int posr = 0;
    int num =0;
    while(1){
        if(nn == 0) break;
        for(int i = nn; i >= 1; i--){
            if(b[i]){
                nn -= i;
                cc[++num] = 1;
                num += b[i];
                break;
            }
        }
    }
    for(int i = 1; i <= num; i++){
        if(cc[i]) ss += "1";
        else ss += "0";
        cc[i] = 0;
    }
}
int main(){
   freopen("string.in", "r", stdin);
   freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> c >> t;
    init();
    while(t--){
        int k;
        cin >> n >> k >> s;
        int minn = INF;
        cnt = 0;
        n--;
        ss = "";
        ans = n + (n + 1) * n / 2;
        if(k < ans || n == 0){
            cout << "Impossible" << endl;
            continue;
        }
        else if(ans == k){
            cout << s << endl;
            continue;
        }
        for(int i = 1; i <= n + 1; i++) ss += "0";
        int anss = n * (n + 1) / 2;
        //cnt += ans;
        k -= ans;
        int cnt1 = 0, pos2 = 0;
        while(1){
           if(k < 0) break;
           if(k == 0){
                if(minn > cnt) minn = cnt, pos2 = 0, cnt1 = cnt;
                break;
           }
           if(k <= anss){
                int pos = check(k);
                if(pos + cnt < minn){
                    minn = pos + cnt;
                    pos2 = k, cnt1 = cnt;
                }
           }
            cnt++;
            k -= n;
            //cout << cnt << " " << k << endl;
        }
        for(int i = 1; i <= cnt1; i++) ss += "0";
       // cout << ss;
        check2(pos2);
        cout << ss << endl;
    }
    return 0;
}
/*
wei shen me wo bu hui xie dp, wei shen me ming ming si lu quan dou chu lai le jue wang de
fa xian zhe shi dp????
*/
