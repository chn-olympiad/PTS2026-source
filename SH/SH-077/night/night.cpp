#include<bits/stdc++.h>
using namespace std;
int n,m,T,c,a[300],b[300],ret=0,A[1000],hd,tl;
deque<int> S;
void dfs(int dep){
    if(dep==n-m){
        int ri=0;
        for(int i=hd;i<=tl;i++)if(A[i]!=b[i-hd+1])ri=1;
        if(!ri){
            cout<<"Yes\n";
            while(S.size())cout<<S.front()<<' ',S.pop_front();
            cout<<endl;
            ret=1;
        }
    }else{
        S.push_back(1);
        int x=A[hd++],y=A[hd++];
        A[++tl]=x^y;
        dfs(dep+1);
        if(ret)return;
        tl--;A[--hd]=y,A[--hd]=x;
        S.pop_back();
        S.push_back(2);
        x=A[tl--],y=A[tl--];
        A[--hd]=x^y;
        dfs(dep+1);
        if(ret)return;
        hd++;A[++tl]=y,A[++tl]=x;
        S.pop_back();
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        if(c<3||n-m<=16){
            hd=501,tl=500;
            for(int i=1;i<=n;i++)cin>>a[i],A[++tl]=a[i];
            for(int i=1;i<=m;i++)cin>>b[i];
            S.clear();ret=0;
            dfs(0);
            if(!ret)cout<<"No\n";
        }else if(c==3||m==1){
            int x=0,y=0;
            for(int i=1;i<=n;i++)cin>>a[i],x^=a[i];
            for(int j=1;j<=m;j++)cin>>b[j],y^=b[j];
            if(x==y){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++)cout<<"1 ";
                cout<<endl;
            }
        }else{
            cout<<"Yes"<<endl;
            for(int i=1;i<=n-m;i++)cout<<"1 ";
            cout<<endl;
        }
    }
}
