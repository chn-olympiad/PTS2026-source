#include<bits/stdc++.h>
using namespace std;
bool testbig=false;deque<char>dq,ans;string x,y;
int c,t,n,k,mn;char ch[210];bool fl;
void dfs(int sz){
    bool bl=false;
    if(sz>15||fl)return;
    int sum=0;
    for(int i=0;i<sz;i++){
        bool bbl=true;
        for(int j=i;j<=n+i-1&&j<sz;j++){
            if(ch[j-i]>dq[j]){sum+=sz-j;break;}
            if(ch[j-i]==dq[j]&&j!=n+i-1)++sum;
            if(ch[j-i]!=dq[j])bbl=false;
            if(bbl&&j==n+i-1)bl=true;
        }
    }
    if(sum==k&&bl){
          /*  sum=0;
    for(int i=0;i<sz;i++){
        bool bbl=true;
        for(int j=i;j<=n+i-1&&j<sz;j++){
            if(ch[j-i]>dq[j]){sum+=sz-j;break;}
            if(ch[j-i]==dq[j]&&j!=n+i-1)++sum;
            if(ch[j-i]!=dq[j])bbl=false;
            if(bbl&&j==n+i-1)bl=true;
        }
        cout<<sum<<endl;
    }
    cout<<sum<<'\n';*/
        //for(auto y:dq)cout<<y;
        //cout<<'\n';
        if(dq.size()<mn){
            mn=dq.size();
            ans=dq;
        }
        //fl=true;
    }
    dq.push_back('0');
    dfs(sz+1);dq.pop_back();
    dq.push_back('1');
    dfs(sz+1);dq.pop_back();
}
void solveA(){
    mn=0x3f3f3f3f;
    dfs(0);
    //if(!fl)cout<<"Impossible\n";
    //fl=false;
    if(mn!=0x3f3f3f3f){
        while(ans.size()){
            cout<<ans.front();
            ans.pop_front();
        }
        cout<<endl;
    }
    else cout<<"Impossible\n";
}
void solveB(){
    int ze=n;
    if(k<(1+n)*n/2-1){cout<<"Impossible\n";return;}
    if(k==(1+n)*n/2-1){for(int i=1;i<=n;i++)cout<<0;cout<<endl;return;}
    if(k<(1+n)*n/2-1+n-1){cout<<"Impossible\n";return;}
    k-=((1+n)*n/2-1);
    ze+=k/(n-1)-1;

}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        for(int i=0;i<n;i++)cin>>ch[i];
        if(c>=1&&c<=3)solveA();
        if(c>=4&&c<=6)solveB();
    }
    return 0;
}
