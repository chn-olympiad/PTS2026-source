#include <bits/stdc++.h>
using namespace std;
int vis[20],dp[3005],lst[3005];
unordered_map<int,int> ma;
int n,k;
string S;
int check(int l,int r){
    int id=1;
    for(int i=l;i<=r;i++){
        if(vis[i]==1 && S[id]=='0'){
            return 3;
        }
        if(vis[i]==0 && S[id]=='1'){
            return 1;
        }
        id++;
        if(id==n+1){
            if(i!=r){
                return 3;
            }
            break;
        }
    }
    if(id!=n+1){
        return 1;
    }
    return 2;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        cin>>S;
        S=" "+S;
        if(c<=3){
            bool F=0;
            for(int len=n;len<=15;len++){
                for(int j=0;j<(1<<len);j++){
                    for(int i=1;i<=len;i++){
                        if((1<<i-1)&j){
                            vis[i]=1;
                        }else{
                            vis[i]=0;
                        }
                    }
                    int tong[4]={0,0,0,0};
                    for(int l=1;l<=len;l++){
                        for(int r=l;r<=len;r++){
                            tong[check(l,r)]++;
                        }
                    }
                    if(tong[2] && tong[1]==k){
                        F=1;
                        for(int i=1;i<=len;i++){
                            cout<<vis[i];
                        }
                        cout<<'\n';
                        break;
                    }
                }
                if(F){
                    break;
                }
            }
            if(F==0){
                cout<<"Impossible\n";
            }
        }else if(c<=6){
            ma.clear();
            vector<pair<int,int> > vec;
            if(n==1){
                if(k!=0){
                    cout<<"Impossible\n";
                }else{
                    cout<<0<<'\n';
                }
            }else{
                for(int i=1;;i++){
                    int cnt=0;
                    if(i>=n){
                        cnt=(2+n)*(n-1)/2+(i-n)*(n-1);
                    }else{
                        cnt=(i+1)*i/2;
                    }
                    
                    if(cnt>k){
                        break;
                    }
                    ma[cnt]=i;
                    vec.push_back(make_pair(cnt,i+1));
                }
                int Id=2e8;
                for(int i=0;i<=k;i++){
                    dp[i]=2e8;
                    lst[i]=0;
                }
                dp[0]=0;
                reverse(vec.begin(),vec.end());
                for(int i=0;i<vec.size();i++){
                    if(vec[i].second<=n){
                        dp[0]=2e8;
                    }
                    for(int j=0;j<=k;j++){
                        if(j>=vec[i].first){
                            if(dp[j]>dp[j-vec[i].first]+vec[i].second){
                                dp[j]=dp[j-vec[i].first]+vec[i].second;
                                lst[j]=j-vec[i].first;
                            }
                        }
                    }
                }
                if(dp[k]!=Id){
                    int id=k;
                    bool vis_lst=0;
                    while(id){
                        int N=ma[id-lst[id]];
                        if(vis_lst==0){
                            vis_lst=1;
                        }else{
                            cout<<1;
                        }
                        for(int i=1;i<=N;i++){
                            cout<<0;
                        }
                        id=lst[id];
                    }
                    cout<<'\n';
                }else{
                    cout<<"Impossible\n";
                }
            }
            
        }
    }
    return 0;
}