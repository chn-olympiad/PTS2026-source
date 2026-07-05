#include<bits/stdc++.h>
using namespace std;
int c,T,n,m,a[300],b[300];
vector<int>va,vb,now,temp,ans,pr;
void dfs(int dep){
    //cerr<<dep<<'\n';
    if(dep==n-m+1){
        //cerr<<"cccc\n";
        if(now==vb){
            pr=ans;
        }
        return;
    }
    //cerr<<now.size()<<"ddddd\n";
    int x=now[0],y=now[1];
    temp.clear();
    //cerr<<"bbbb\n";
    for(int i=2;i<now.size();i++){
        temp.push_back(now[i]);
    }
    temp.push_back(x^y);
    now=temp;
    ans.push_back(1);
    dfs(dep+1);
    ans.pop_back();
    temp.clear();
    temp=now;
    now.clear();
    now.push_back(x),now.push_back(y);
    for(int i=0;i<temp.size()-1;i++) now.push_back(temp[i]);
    x=now[now.size()-2],y=now[now.size()-1];
    now.pop_back();
    now.pop_back();
    temp.clear();
    temp.push_back(x^y);
    for(int i:now) temp.push_back(i);
    // for(int i:temp){
    //     cerr<<i<<" ";
    // }
    // cerr<<"ttttt\n";
    now=temp;
    ans.push_back(2);
    dfs(dep+1);
    ans.pop_back();
    temp.clear();
    for(int i=1;i<now.size();i++) temp.push_back(now[i]);
    now=temp;
    now.push_back(x),now.push_back(y);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    while(T--){
        va.clear(),vb.clear();
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            va.push_back(a[i]);
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
            vb.push_back(b[i]);
        }
        if(n==m){
            bool ok=1;
            for(int i=1;i<=n;i++) ok&=(a[i]==b[i]);
            if(ok){
                cout<<"Yes\n";
                cout<<'\n';
            }
            else cout<<"No\n";
            continue;
        }
        if(c<3){
            pr.clear();
            ans.clear();
            now=va;
            //cerr<<"aaaaa\n";
            dfs(1);
            if(pr.empty()) cout<<"No\n";
            else{
                cout<<"Yes\n";
                for(int i:pr) cout<<i<<" ";
                cout<<'\n';
            }
            continue;
        }
        int cnt=0;
        for(int i=1;i<=n;i++){
            cnt^=a[i];
        }
        int cnt2=0;
        for(int i=1;i<=m;i++) cnt2^=b[i];
        if(cnt!=cnt2){
            cout<<"No\n";
        }else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<"1 ";
            cout<<'\n';
        }
    }
}