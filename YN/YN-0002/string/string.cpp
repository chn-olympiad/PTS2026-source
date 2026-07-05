#include <bits/stdc++.h>
using namespace std;
#define int long long
const int Inf=1e9,N=205;
string s,ans;
int len,suf[N],n,k;
bool an[N],flag;
bool check(int m){
    bool fl1=0;
    int cnt1=0;
    string s2;
    for(int i=1;i<=m;i++) s2=s2+char(an[i]+'0');
    for(int i=1;i<=m;i++){
        for(int j=i;j<=m;j++){
            string s3=s2.substr(i-1,j-i+1);
            if(s3==s) fl1=1;
            if(s3<s) cnt1++;
        }
    }
    if(cnt1!=k||!fl1) return 0;
    cout<<s2<<"\n";
    return 1;
}
void dfs(int x,int m){
    if(flag) return;
    if(x>m){
        if(check(m)) flag=1;
        return;
    }
    an[x]=0;
    dfs(x+1,m);
    an[x]=1;
    dfs(x+1,m);
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int id,t;
    cin>>id>>t;
    for(int i=1;i<=200;i++) suf[i]=suf[i-1]+i;
    while(t--){
        len=Inf;flag=0;
        cin>>n>>k>>s;
        if(id>=1&&id<=3){
            for(int i=1;i<=15;i++){
                dfs(1,i);
                if(flag) break;
            }
            if(!flag) cout<<"Impossible\n";
        }
        if(id>=4&&id<=6){
            int sum=suf[n-1]+n-1;
            int j=0;
            while(1){
                if(sum>k) break;
                int res=j+n,tmp=sum;
                string s1=s;
                for(int i=n-1;i>=1;i--){
                    if(suf[i]+tmp<=k){
                        tmp+=suf[i];res=res+i+1;
                        s1=s1+"1";
                        for(int j=1;j<=i;j++) s1=s1+"0";
                    }
                }
                if(tmp==k&&res<len) len=res,ans=s1;
                sum=sum+n-1,j++;s=s+"0";
            }
            if(len==Inf) cout<<"Impossible\n";
            else cout<<ans<<"\n";
        }
    }
    return 0;
}
//30pts lsy help me!
