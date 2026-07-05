#include <bits/stdc++.h>
#define ll long long
using namespace std;

const ll mod=998244353;

ll qkp(ll a,ll k){
    ll ans=1;
    while (k){
        if (k&1)ans*=a,ans%=mod;
        a*=a,a%=mod;
        k>>=1;
    }
    return ans;
}

inline ll read(){
    ll x=0;char c=getchar();
    while (!isdigit(c))c=getchar();
    while (isdigit(c))x=(x<<1)+(x<<3)+(c^48),c=getchar();
    return x;
}

ll nxt[505],sm[505],n,k;
char s[505];

/*
ll check(string t){
    ll m=t.size()-1,S=0,F=0,j=0,ct=0;
    for (ll i=1;i<=m;i++){
        ll x=j;
        while (x){
            if (s[x+1]!=t[i]){
                if (x==n);
                else{
                    if (t[i]<s[x+1])ct++;
                    else;
                }
            }
            x=nxt[x];
        }
        while (j&&s[j+1]!=t[i]){
            j=nxt[j];
        }
        if (s[j+1]==t[i]){
            j++;
            if (s[j]!=s[1]&&t[i]<s[1])ct++;
        }else{
            if (t[i]<s[1])ct++;
        }
        if (j==n)F=1,S--;
        S+=ct+sm[j];
    }
    return F&&k==S;
}*/

int dp[505][505][55][2];
int dp2[2005][2];
array<ll,3> pre2[2005][2];
array<int,5> pre[505][505][55][2];

array<ll,4> trans(ll S,ll ct,ll x,ll F,ll c){
                ll tmp=x;
                while (tmp){
                    if (s[tmp+1]-'0'!=c){
                        if (tmp==n);
                        else{
                            if (c<s[tmp+1]-'0')ct++;
                            else;
                        }
                    }
                    tmp=nxt[tmp];
                }
                while (x&&s[x+1]-'0'!=c){
                    x=nxt[x];
                }
                if (s[x+1]-'0'==c){
                    x++;
                    if (s[x]!=s[1]&&c<s[1]-'0')ct++;
                }else{
                    if (c<s[1]-'0')ct++;
                }
                if (x==n)F=1,S--;

                S+=ct+sm[x];
    return {S,ct,x,F};
}

void print(ll i,ll j,ll k,ll l){
    if (i==0&&j==0&&k==0&&l==0)return;
    auto P=pre[i][j][k][l];
    print(P[0],P[1],P[2],P[3]);
    cout<< P[4];
}

void print2(ll i,ll j,ll op=1){
    if (i==0&&j==0)return;
    auto P=pre2[i][j];
    print2(P[0],P[1]);
    for (ll i=0;i<P[2];i++)cout<< 0;
    if (op)cout<<1;
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0);cout.tie(0);
    ios::sync_with_stdio(false);
    ll c,T;
    cin >> c >> T;
    while (T--){
        cin >> n >> k;
        string S;
        cin >> S;
        for (ll i=1;i<=n;i++){
            s[i]=S[i-1];
        }
        s[n+1]='\0';
        sm[1]=1;
        for (ll i=2,j=0;i<=n;i++){
            while (j&&s[j+1]!=s[i])j=nxt[j];
            if (s[j+1]==s[i])j++;
            nxt[i]=j;
            sm[i]=sm[nxt[i]]+1;
            //cout<< nxt[i]<<",";
        }
        //cout<<"\n";
        /*
        ll fl=0;string ans;
        for (ll L=1;L<=15;L++){
            //cout<<"!!"<<L<<"\n";
            for (ll i=0;i<(1<<L);i++){
                string t="*";
                for (ll j=0;j<L;j++){
                    t+=(char)((i>>j&1)+'0');
                }
                //cout<<"??"<<i<<"-->"<<t<<"\n";
                if (check(t)){
                    fl=1;ans=t;
                    break;
                }
                //cout<<"DONE\n";
            }
            if (fl)break;
        }*/
        if (c<=3||7<=c&&c<=15){
            for (ll i=0;i<=k;i++)
            for (ll j=0;j<=k;j++)
                for (ll l=0;l<=n;l++)
                    dp[i][j][l][0]=dp[i][j][l][1]=1e9;
        dp[0][0][0][0]=0;
        for (ll i=0;i<=k;i++){
            for (ll j=0;j<=k;j++){
                for (ll l=0;l<=n;l++){
                    for (ll F=0;F<=1;F++){
                        if (dp[i][j][l][F]>=1e9)continue;
                        for (ll c=0;c<=1;c++){
                            array<ll,4> to=trans(i,j,l,F,c);
                            if (to[0]<=k&&to[1]<=k){
                                int &t=dp[to[0]][to[1]][to[2]][to[3]],v=dp[i][j][l][F]+1;
                                if (v<t){
                                    t=v;
                                    pre[to[0]][to[1]][to[2]][to[3]]={i,j,l,F,c};
                                }
                            }

                        }
                    }
                }
            }
        }
        //cout<< brute(ans)<<"\n";
        int ans=1e9;
        ll p=-1,q=-1;
        for (ll j=0;j<=k;j++)
            for (ll l=0;l<=n;l++){
                if (dp[k][j][l][1]<ans){
                    ans=dp[k][j][l][1];
                    p=j,q=l;
                }
            }
        if (ans<1e9){
            print(k,p,q,1);
            cout<<"\n";
        }
        else{
            cout<<"Impossible\n";
        }

        }else if (4<=c&&c<=6){
            for (ll i=0;i<=k;i++)dp2[i][0]=dp2[i][1]=1e9;
            dp2[0][0]=0;
            for (ll i=0;i<=k;i++){
                for (ll T=0;T<=1;T++){
                    //cout<<i<<","<<T<<":"<<dp2[i][T]<<"\n";
                    for (ll j=1;j<=k;j++){
                        ll nw=i+(j<=n?j*(j+1)/2:n*(n+1)/2+(j-n)*n)-max(0ll,j-n+1),nt=T|(j>=n);
                        if (nw<=k){
                            if (dp2[nw][nt]>dp2[i][T]+j+1){
                                dp2[nw][nt]=dp2[i][T]+j+1;
                                pre2[nw][nt]={i,T,j};
                            }
                        }
                    }
                }
            }
            ll ans=dp2[k][1];
            if (ans<1e9){
                print2(k,1,0);
                cout<<"\n";
            }else{
                cout<<"Impossible\n";
            }
        }else if (7<=c&&c<=9){

        }

    }
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
