#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll inf = 1e18;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w = 1; n = 0; char ch = getchar();
    while (!isdigit(ch) && ch!=EOF){
        if (ch=='-') w = -1;
        ch = getchar();
    }
    while (isdigit(ch) && ch!=EOF){
        n = n*10 + ch-'0';
        ch = getchar();
    }
    n *= w;
}
const ll N = 55, L = 405, K = 2005;
ll n,m;
char ch[N]; ll a[N];
ll lc[N][N];
ll to[N][2], vk[N][2], vb[N][2], fn[N], fv[N][N];
bool f[L][N][K][2];
bool cmp(ll lim,ll p,ll o){
    if (lim==n && lc[1][p]==n) return false;
    if (lc[1][p]<lim-p+1) return a[p+lc[1][p]] < a[1+lc[1][p]];
    return o < a[1+(lim-p+1)];// a[lim+1] < o;
    // return a[1+(lim-p+1)] > a[lim+1];
}
ll end_calc(ll x){
    ll i, ans = 0;
    fr(i,1,x){
        ll mx = min(x-i+1,n-1);
        if (lc[1][i]<x-i+1 && ch[1+lc[1][i]]<ch[i+lc[1][i]]) Min(mx,lc[1][i]);
        fv[x][i] = mx;
        // if (lc[1][i]>x-i+1) continue;
        // if (ch[1+lc[1][i]]<ch[x+lc[1][i]]) continue;
        ans += mx;
    }
    return ans;
}
void init(){
    ll i,o,j,k;
    memset(lc,0,sizeof(lc));
    fr(i,1,n){
        fr(j,1,n){
            ll k = 0;
            while (max(i,j)+k<=n && a[i+k]==a[j+k]) k++;
            lc[i][j] = k;
        }
    }
    memset(vk,0,sizeof(vk)), memset(vb,0,sizeof(vb)), memset(fn,0,sizeof(fn));
    fr(i,0,n) fn[i] = end_calc(i);
    fr(i,0,n) fr(o,0,1){
        fr(j,1,i+1)
            if (lc[1][j]>=i-j+1 && a[i-j+2]==o) break;
        // printf("i = %lld , j = %lld\n",i,j);
        to[i][o] = i-j+2;
        fr(k,1,min(i,j-1)){
            vb[i][o] += fv[i][k];
            if (cmp(i,k,o)){
                vk[i][o]++;
                // vb[i][o] += 
                // if (i==n && lc[1][k]==n) 
                // if (lc[1][k]<i-k+1) vb[i][o] += i-(k+lc[1][k]);
            }
            // else {
                // 
            // }
        }
        if (!to[i][o]){
            if (o<a[1]) vk[i][o]++;
        }
        printf("%lld + %lld : to = %lld , vk = %lld , vb = %lld\n",i,o,to[i][o],vk[i][o],vb[i][o]);
    }
}
bool check(ll len){
    // printf("check %lld\n",len);
    ll i,j,k,p,tk;
    fr(i,0,len+2) memset(f[i],0,sizeof(f[i]));
    f[0][0][0][0] = 1;
    fr(i,1,len){
        fr(j,0,min(n,i)) fr(k,0,m) fr(p,0,1) if (f[i-1][j][k][p]){
            // if (j==n) f[i-1][j][k][1] = true;
            tk = k+vk[j][0]*(len-i+1)+vb[j][0];
            if (tk<=m)
                f[i][to[j][0]][tk][p|(to[j][0]==n)] = true;
            tk = k+vk[j][1]*(len-i+1)+vb[j][1];
            if (tk<=m)
                f[i][to[j][1]][tk][p|(to[j][1]==n)] = true;
        }
    }
    fr(i,0,n){
        // printf("%lld : fn = %lld , %lld\n",i,fn[i],f[len][i][m-fn[i]][1]);
        if (fn[i]<=m && f[len][i][m-fn[i]][1]) return true;
    }
    return false;
}
void print(ll len,ll i,ll j,ll k,ll p){
    // printf("%lld %lld %lld %lld %lld\n",len,i,j,k,p);
    // printf("f = %lld\n",f[i][j][k][p]);
    if (!i) return ;
    ll ii=i-1,jj,kk,pp;
    fr(jj,0,min(n,ii+1)) fr(kk,0,m) fr(pp,0,1) if (f[ii][jj][kk][pp]){
        // printf("%lld %lld %lld\n",to[jj][0],kk+vk[jj][0]*(len-i+1)+vb[jj][0],pp|(to[jj][0]==n));
        if (to[jj][0]==j && kk+vk[jj][0]*(len-i+1)+vb[jj][0]==k && (pp|(to[jj][0]==n))==p){
            print(len,ii,jj,kk,pp);
            putchar('0');
            return ;
        }
        // printf("%lld %lld %lld\n",to[jj][1],kk+vk[jj][1]*(len-i+1)+vb[jj][1],pp|(to[jj][1]==n));
        if (to[jj][1]==j && kk+vk[jj][1]*(len-i+1)+vb[jj][1]==k && (pp|(to[jj][1]==n))==p){
            print(len,ii,jj,kk,pp);
            putchar('1');
            return ;
        }
    }
    printf("!!!\n");
}
void work(){
    ll i,j,k;
    read(n), read(m);
    scanf("%s",ch+1), ch[n+1] = ch[n+2] = ch[n+3] = '#';
    memset(a,-1,sizeof(a));
    ll ss = 0;
    fr(i,1,n) a[i] = ch[i]-'0', ss += a[i];
    if (!ss && (n*(n+1)/2-1)>m){ printf("Impossible\n"); return ; }
    init();
    // printf("check 4 = %lld\n",check(4));
    // return ;
    fr(i,n,L-5){
        bool flag = check(i);
        ll s = 0, mx = -1;
        fr(k,1,m){
            fr(j,0,n)
                if (fn[j]<=k && f[i][j][k-fn[j]][1]){
                    s++;
                    mx = k;
                    break;
                }
        }
        printf("%lld %lld\n",s,mx);
        if (!flag) continue;
        // if (!check(i)) continue;
        ll x = -1;
        fr(j,0,n)
            if (fn[j]<=m && f[i][j][m-fn[j]][1]) x = j;
        // printf("x = %lld\n",x);
        print(i,i,x,m-fn[x],1), putchar('\n');
        return ;
    }
    printf("Impossible\n");
}
int main(){
    freopen("string2.in","r",stdin);
    freopen("string.out","w",stdout);
    ll cid,qt; read(cid), read(qt);
    while (qt--) work();
    return 0;
}
//g++ string.cpp -o a -Wall -O2