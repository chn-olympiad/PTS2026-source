#include <bits/stdc++.h>
#define ll long long
#define up(i,a,b) for (int i=(a);i<=(b);i++)
#define down(i,a,b) for (int i=(a);i>=(b);i--)
using namespace std;
const int N=205,K=3005;
int n,k;
char s[N];

namespace solve1{
    char t[25];
    bool check(int len,int mk){
        up(i,1,len){
            if (mk>>i-1&1) t[i]='1';
            else t[i]='0';
        }
        bool flag=false;
        int cnt=0;
        up(l,1,len){
            int pos=1;
            up(r,l,len){
                if (s[pos]==t[r]){
                    if (r-l+1<n) cnt++;
                    else{
                        flag=true;
                        break;
                    }
                }
                else if (s[pos]<t[r]) break;
                else{
                    cnt+=len-r+1;
                    break;
                }
                pos++;
            }
            if (cnt>k) break;
        }
        return flag&&cnt==k;
    }
    void solve(){
        cin>>n>>k;
        up(i,1,n) cin>>s[i];
        up(len,1,15){
            up(mk,0,(1<<len)-1) if (check(len,mk)){
                up(i,1,len){
                    if (mk>>i-1&1) cout<<'1';
                    else cout<<'0';
                }
                cout<<'\n';
                return;
            }
        }
        cout<<"Impossible\n";
    }
}

namespace solve2{
    int b[N];
    void kmp(){
        int j=0;
        up(i,2,n){
            while (j&&s[j+1]!=s[i]) j=b[j];
            if (s[j+1]==s[i]) j++;
            b[i]=j;
        }
    }
    int nxt[N][2],cnt[N][2];

    void pre(){
        s[n+1]='$';
        up(i,1,n){
            up(op,0,1){
                int j=i;
                while (j&&s[j+1]-'0'!=op) j=b[j];
                nxt[i][op]=j;
            }
        }

        up(i,1,n){
            cnt[i][0]=cnt[i][1]=0;
            int j=i;
            if (s[i+1]=='1') cnt[i][1]++;
            if (s[i+1]=='0') cnt[i][0]++;
            cnt[i][0]+=cnt[b[i]][0];
            cnt[i][1]+=cnt[b[i]][1];
        }
//        up(i,1,n) cerr<<b[i]<<' ';cerr<<'\n';
//        cerr<<"cnt0:";up(i,1,n) cerr<<cnt[i][0]<<' ';cerr<<'\n';
//        cerr<<"cnt1:";up(i,1,n) cerr<<cnt[i][1]<<' ';cerr<<'\n';

    }

    bitset<K> f[N][N][2];

    bool check(int len){
        up(i,0,len) up(j,0,n) up(o,0,1) f[i][j][o].reset();
        f[0][0][0][0]=1;
        up(i,0,len-1){
            up(j,0,n) up(num,0,k) up(o,0,1){//j是border长度
                if (f[i][j][o][num]==0) continue;
                up(op,0,1){
                    int numm=num,oo=o;
                    int jj=nxt[j][op];
                    if (op==0){
                        numm+=cnt[j][1]*(len-i);
                        numm+=cnt[j][0];
                        if (n>1&&jj==n-1&&s[n]=='0') numm--;
                        if (s[1]=='1') numm+=len-i;
                        else if (n>1) numm++;
                    }
                    else{
                        numm+=cnt[j][1];
                        if (n>1&&jj==n-1&&s[n]=='1') numm--;
                        if (s[1]=='1'&&n>1) numm++;
                    }
                    if (s[jj+1]-'0'==op) jj++;
                    if (jj==n) oo=1;

                    if (numm>k) continue;
                    f[i+1][jj][oo][numm]=1;
                }
            }
        }
        bool flag=false;
        up(j,0,n) if (f[len][j][1][k]) flag=true;
        if (!flag) return false;
        up(j,0,n) f[len][j][0].reset();
        down(i,len-1,0){
            up(j,0,n) up(num,0,k) up(o,0,1){//j是border长度
                if (f[i][j][o][num]==0) continue;
                bool flag=false;
                up(op,0,1){
                    int numm=num,oo=o;
                    int jj=nxt[j][op];
                    if (op==0){
                        numm+=cnt[j][1]*(len-i);
                        numm+=cnt[j][0];
                        if (n>1&&jj==n-1&&s[n]=='0') numm--;
                        if (s[1]=='1') numm+=len-i;
                        else if (n>1) numm++;
                    }
                    else{
                        numm+=cnt[j][1];
                        if (n>1&&jj==n-1&&s[n]=='1') numm--;
                        if (s[1]=='1'&&n>1) numm++;
                    }
                    if (s[jj+1]-'0'==op) jj++;
                    if (jj==n) oo=1;

                    if (numm>k) continue;
                    if (f[i+1][jj][oo][numm]) flag=true;
                }
                if (!flag) f[i][j][o][num]=0;
            }
        }
        int j=0,o=0,num=0;
        up(i,0,len-1){
            bool flag=false;
            up(op,0,1){
                if (flag) continue;
                int numm=num,oo=o;
                int jj=nxt[j][op];
                if (op==0){
                    numm+=cnt[j][1]*(len-i);
                    numm+=cnt[j][0];
                    if (n>1&&jj==n-1&&s[n]=='0') numm--;
                    if (s[1]=='1') numm+=len-i;
                    else if (n>1) numm++;
                }
                else{
                    numm+=cnt[j][1];
                    if (n>1&&jj==n-1&&s[n]=='1') numm--;
                    if (s[1]=='1'&&n>1) numm++;
                }
                if (s[jj+1]-'0'==op) jj++;
                if (jj==n) oo=1;

                if (numm>k) continue;
                if (f[i+1][jj][oo][numm]){
                    cout<<op;
                    j=jj,o=oo,num=numm;
                    flag=true;
                }
            }
        }
        cout<<'\n';
        return true;
    }
    void solve(){
        cin>>n>>k;
        up(i,1,n) cin>>s[i];
        kmp();
        pre();
        int t=1;
        while (t*t<=k) t++;
        up(len,n,n+t*2){
            if (check(len)) return;
        }
        cout<<"Impossible\n";
    }
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;cin>>c>>t;
    while (t--){
        if (c<=3) solve1::solve();
        else solve2::solve();
    }
    return 0;
}
