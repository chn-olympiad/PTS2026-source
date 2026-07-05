#include<bits/stdc++.h>
using namespace std;
int c,_,n,k;
string s;
int minlen;
int a[16]={};
string ans;
bool check(int len){
    int K=0;
    for(int l=1;l<=len;l++){
        for(int r=l;r<=len;r++){
            bool flag=0;
            for(int i=l;i<=r;i++){
                if(i-l>=n)break;
                if(a[i]+'0'<s[i-l]){
                    flag=1;
                    break;
                }
            }
            if(flag)K++;
            if(K>k)return 0;
        }
    }
    return K==k;
}
void dfs(int LIMIT,int pos,int l,int r){
    if(minlen<=LIMIT)return ;
    if(pos>=l&&pos<=r){
        dfs(LIMIT,r+1,l,r);
    }
    if(pos>LIMIT){
        if(check(LIMIT)){
            minlen=LIMIT;
            ans="";
            for(int i=1;i<=LIMIT;i++){
                ans+=(char)(a[i]+'0');
            }
        }
        return ;
    }
    for(int i=0;i<=1;i++){
        a[pos]=i;
        dfs(LIMIT,pos+1,l,r);
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>_;
    while(_--){
        cin>>n>>k>>s;
        if(s[0]=='1'&&k<n*(n+1)/2-1){
            cout<<"Impossible\n";
            continue;
        }
        if(c>=1&&c<=3){
            minlen=16;
            for(int l=1;l<=15-n+1;l++){
                int r=l+n-1;
                memset(a,0,sizeof(a));
                for(int i=l;i<=r;i++){
                    a[i]=s[i-l]-'0';
                }
                for(int len=r;len<minlen;len++){
                    dfs(len,1,l,r);
                }
            }
            if(minlen==16){
                cout<<"Impossible\n";
            }else{
                cout<<ans<<endl;
            }
        }else if(c>=4&&c<=6){
            //TODO
            //not completed! Gets WA!!!
            for(int i=1;i<=n;i++)cout<<0;
            int cur=k-(1ll*n*(n+1)/2-1);
            int delta=n-1;
            int cnt=n;
            while(cur){
                cnt++;
                if(delta>cur){
                    cout<<1;
                    delta=1;
                }else{
                    cur-=delta;
                    cout<<0;
                    delta=min(delta+1,n-1);
                }
            }
            cout<<'\n';
            cout<<cnt<<endl;
        }else{
            cout<<"Impossible\n";
        }
    }
    return 0;
}
