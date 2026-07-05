#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,nxt[2005][2005];
set<int> h[2005];
bool flag;
string s;
void dfs(int x,int y,string tmp){
    if(x==y+1){
        map<string,int>mp;
        int cnt=0;
        for(int i=0;i<y;i++){
            string tt;
            for(int j=i;j<y;j++){
                tt+=tmp[j];
                mp[tt]++;
                if(tt<s)cnt++;
                else break;
            }
        }
        if(cnt==k&&mp[s])flag=true,cout<<tmp<<endl;
        return;
    }
    dfs(x+1,y,tmp+'0');
    if(flag)return;
    dfs(x+1,y,tmp+'1');
}
int calc(int x){
    int tt=min(x,n-1);
    return (x+x-tt+1)*tt/2;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        if(c<=3){
            flag=false;
            for(int i=n;i<=15&&!flag;i++)dfs(1,i,"");
            if(!flag)cout<<"Impossible\n";
        }else{
            if(k<(n+2)*(n-1)/2)cout<<"Impossible\n";
            else{
                string ans;
                nxt[0][0]=-1;
                h[0].clear();
                h[0].insert(0);
                for(int i=2;i<=2000;i++){
                    for(int j=0;j<=k;j++)nxt[i][j]=-1;
                    for(int j=1;j<i;j++){
                        int tt=calc(j);
                        for(int l:h[i-j-1]){
                            if(l+tt>k)break;
                            if(nxt[i][l+tt]==-1)nxt[i][l+tt]=i-j-1;
                        }
                    }
                    if(~nxt[i][k]){
                        int tt=i,ttt=k;
                        while(~nxt[tt][ttt]){
                            int tmp=nxt[tt][ttt];
                            for(int j=1;j<tt-tmp;j++)ans+='0';
                            ans+='1';
                            ttt-=calc(tt-tmp-1);
                            tt=tmp;
                        }
                        break;
                    }
                    h[i].clear();
                    for(int j=0;j<=k;j++)if(~nxt[i][j])h[i].insert(j);
                }
                for(int i=0;i<ans.size()-1;i++)cout<<ans[i];
                cout<<endl;
            }
        }
    }
}