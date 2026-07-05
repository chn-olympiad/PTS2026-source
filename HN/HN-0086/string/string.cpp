#include<bits/stdc++.h>
using namespace std;
const int N = 201;
int c, T, n, k, s[N], t[N];
void solve_sm(){
    for(int len=n;len<=15;++len){
        for(int m = 0;m<(1<<len);++m){
            for(int i=0;i<len;++i) t[i] = ((m>>i)&1);
            // check contain
            bool con = false;
            for(int i=0;i+n<=len;++i){
                bool co = true;
                for(int j=0;j<n;++j) if (t[j+i] != s[j]) {co=false; break;}
                if (co) {con=true; break;}
            }
            if (!con) continue;
            // calc strict less
            int cnt = 0;
            for(int l=0;l<len;++l) for(int r=l;r<len;++r){
                int comp = 0;
                for(int j=0;j<=r-l&&j<n;++j){
                    int s1 = s[j], t1 = t[j+l];
                    if (s1 < t1) {comp = 1; break;}
                    if (s1 > t1) {
                        comp = -1;
                        break;
                    }
                }
                if (!comp) comp = (r-l+1 < n ? -1 : 1);
                if (comp==-1) ++cnt;
            }
            if (cnt == k){
                for(int i=0;i<len;++i) cout<<t[i];
                cout<<'\n';
                return;
            }
        }
    }cout << "Impossible\n";
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        for(int i=0;i<n;++i){
            char c;
            cin>>c;
            s[i] = c-'0';
        }
        if (c<=3){
            solve_sm();
        } else cout << "Impossible\n";
    }
    return 0;
}