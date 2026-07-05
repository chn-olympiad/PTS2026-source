#include<bits/stdc++.h>
using namespace std;
const int N=3e3+3,inf=2e9;
int c,T,n,k,res[N];
pair<int,vector<int>>f[N];
string s,ans;
inline int cmp(string a,string b){
    if(a==b)return 0;
    int len=max(a.size(),b.size());
    for(int i=0;i<len;i++){
        if(a[i]<b[i])return 0;
        if(a[i]>b[i])return 1;
    }
    if(a.size()>b.size())return 1;
    return 0;
}
string solve(int len){
    for(int state=0;state<(1<<len);state++){
        string str="";int tmp=state,cnt=0;
        for(int i=1;i<=len;i++){
            if(tmp&1)str='1'+str;
            else str='0'+str;
            tmp>>=1;
        }
        bool find=false;
        for(int i=0;i<=str.size()-s.size();i++){
            bool success=true;
            for(int j=0;j<s.size();j++){
                if(str[i+j]!=s[j])success=false;
            }
            if(success)find=true;
        }
        if(!find)continue;
        for(int l=0;l<len;l++){
            for(int r=l;r<len;r++){
                string sub="";
                for(int i=l;i<=r;i++)sub=sub+str[i];
                if(cmp(s,sub)==1)cnt++;
            }
        }
        if(cnt==k)return str;
    }
    return "qwq";
}
inline void solveb(){
    while(T--){
        cin>>n>>k>>s;
        for(int i=1;i<=3000;i++){
            if(i>=n)res[i]=(i+i-n+2)*(n-1)/2;
            else res[i]=i*(i+1)/2;
        }
        for(int i=1;i<=3000;i++)f[i].first=inf,f[i].second.clear();
        f[0].first=0;
        for(int i=1;i<=3000;i++){
            if(res[i]<=3000)f[res[i]].first=i,f[res[i]].second.push_back(i);
        }
        for(int i=1;i<=3000;i++){
            for(int j=1;j<=3000;j++){
                if(i<res[j]||f[i-res[j]].first==inf)continue;
                if(f[i].first>f[i-res[j]].first+j+1){
                    f[i].first=f[i-res[j]].first+j+1;
                    f[i].second=f[i-res[j]].second;f[i].second.push_back(j);
                }
            }
        }
        bool success=false;
        for(int v:f[k].second)if(v>=n)success=true;
        if(!success)cout<<"Impossible"<<'\n';
        else{
            for(int i=0;i<f[k].second.size();i++){
                int cnt=f[k].second[i];
                for(int j=1;j<=cnt;j++)cout<<0;
                if(i!=f[k].second.size()-1)cout<<1;
            }
            cout<<'\n';
        }
    }
}
inline void solvec(){
    while(T--){
        cin>>n>>k>>s;int minlen=-1;
        for(int i=1;i<=3000;i++){
            if(i*(i+1)/2>=k)minlen=i;
            break;
        }
        if(n*(n+1)/2>k){
            cout<<"Impossible\n";
            continue;
        }
        for(int len=minlen;;len++){
            int need=len*(len+1)/2-k;
            bool success=false;
            for(int j=n;j<=len;j++){
                int qwq=(j-n+1+j-n+2)*(j-n+1)/2;
                if(qwq>need)break;
                if((need-qwq)%(n-j+1)==0&&j+(need-qwq)/(n-j+1)<=len){
                    success=true;
                    int end0=(need-qwq)/(n-j+1);
                    for(int z=1;z<=len-j-end0;z++)cout<<0;
                    for(int z=1;z<=j;z++)cout<<1;
                    for(int z=1;z<=end0;z++)cout<<0;
                    cout<<'\n';
                    break;
                }
            }
            if(success)break;
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    if(c==4||c==5||c==6){
        solveb();
        return 0;
    }
    if(c==7||c==8||c==9){
        solvec();
        return 0;
    }
    while(T--){
        cin>>n>>k>>s;
        for(int i=n+1;i<=15;i++){
            ans=solve(i);
            if(ans!="qwq")break;
        }
        if(ans=="qwq")cout<<"Impossible"<<'\n';
        else cout<<ans<<'\n';
    }
    return 0;
}
