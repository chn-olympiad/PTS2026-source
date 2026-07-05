#include<bits/stdc++.h>
#define eb emplace_back
#define fi first
#define se second 
using namespace std;
const int inf=0x3f3f3f3f;
void chkmin(int &x,int y){ x=min(x,y); }
int test_id,T,n,k;
char s[205];
vector<char> ans;
bool have_ans;
// bool Check(){
//     int cnt=0,m=ans.size();
//     bool appear=false;
//     vector<char> t(m+1);
//     for(int i=1;i<=m;i++) t[i]=ans[i-1];
//     for(int l=1;l<=m;l++){
//         int LCP=0;
//         while(LCP<n&&l+LCP<=m&&s[1+LCP]==t[l+LCP]) LCP++;
//         if(LCP==n) appear=true,cnt+=n-1;
//         else{
//             if(l+LCP<=m&&t[l+LCP]<s[1+LCP]) cnt+=m-l+1;
//             else cnt+=LCP;
//         } 
//     }
//     return cnt==k&&appear;
// }
namespace sub1{
    char t[20];
    bool check(int m){
        int cnt=0;
        bool appear=false;
        for(int l=1;l<=m;l++){
            int LCP=0;
            while(LCP<n&&l+LCP<=m&&s[1+LCP]==t[l+LCP]) LCP++;
            if(LCP==n) appear=true,cnt+=n-1;
            else{
                if(l+LCP<=m&&t[l+LCP]<s[1+LCP]) cnt+=m-l+1;
                else cnt+=LCP;
            } 
        }
        return cnt==k&&appear;
    }
    bool solve(int m){
        for(int S=0;S<(1<<m);S++){
            for(int i=0;i<m;i++) t[i+1]=(S>>i&1)+'0';
            if(check(m)){
                for(int i=1;i<=m;i++) ans.eb(t[i]);
                return true;
            }
        }
        return false;
    }
    void work(){
        have_ans=false;
        for(int len=n;len<=15;len++) if(solve(len)){
            have_ans=true;
            break;
        }
    }
}
namespace sub2{
    const int N=3e3+5;
    int val(int len){
        if(len<n) return len*(len+1)/2;
        //len+(len-1)+...+(len-n+2)
        return (2*len-n+2)*(n-1)/2;
    }
    int f[N][2];
    pair<int,int> g[N][2];
    void dfs(int i,int o){
        if(i==0) return;
        int o2=g[i][o].fi,len=g[i][o].se;
        if(o2!=-1){
            dfs(i-val(len),o2);
            ans.eb('1');
        }
        for(int j=1;j<=len;j++) ans.eb('0');
    }
    void work(){
        memset(f,0x3f,sizeof f);
        f[0][0]=0,g[0][0]={-1,0};
        for(int len=1;val(len)<=k;len++){
            if(len<f[val(len)][len>=n]){
                f[val(len)][len>=n]=len;
                g[val(len)][len>=n]={-1,len};
            }
        }
        for(int i=0;i<k;i++){
            for(int o:{0,1}){
                if(f[i][o]==inf) continue;
                for(int len=1;i+val(len)<=k;len++){
                    int res=f[i][o]+1+len;
                    if(res<f[i+val(len)][o||(len>=n)]){
                        f[i+val(len)][o||(len>=n)]=res;
                        g[i+val(len)][o||(len>=n)]={o,len};
                    }
                }
            }
        }
        if(f[k][1]==inf){
            have_ans=false;
            return;
        }
        have_ans=true;
        dfs(k,1);
    }
}
void Main(){
    cin>>n>>k>>(s+1);
    ans.clear(),have_ans=false;
    if(test_id<=3) sub1::work();
    else if(test_id<=6) sub2::work();
    if(!have_ans) puts("Impossible");
    else{
        for(char c:ans) putchar(c);
        puts("");

        // assert(Check());   //Green_White

    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0);
    cin>>test_id>>T;
    while(T--) Main();
    return 0;
}