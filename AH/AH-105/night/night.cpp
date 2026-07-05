#include<bits/stdc++.h>
using namespace std;
deque<long long>a,b;
long long c,t,n,m,num,xa[300],xb[300];vector<long long>ans,empt;bool bl;
void dfs(long long n,deque<long long> a,vector<long long>step){
   // if(bl)return;
    if(n==m){
        if(a==b){
            bl=true;
            ans=step;
        }
      //  cout<<a[0]<<' '<<a[1]<<'\n';
      //  for(auto y:step)cout<<y<<' ';
       // cout<<'\n';
       // for()
        return;
    }
    deque<long long>temp;temp=a;
    long long x=temp.front();temp.pop_front();long long y=temp.front();temp.pop_front();
    temp.push_back(x^y);step.push_back(1);
    dfs(n-1,temp,step);
    temp=a;step.pop_back();
    x=temp.back();temp.pop_back();y=temp.back();temp.pop_back();
    temp.push_front(x^y);step.push_back(2);
    dfs(n-1,temp,step);
}
int main(){
  freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    if(c==1||c==2){
         while(t--){
        cin>>n>>m;bl=false;
        for(long long i=1;i<=n;i++){cin>>num;a.push_back(num);}
        for(long long i=1;i<=m;i++){cin>>num;b.push_back(num);}
        dfs(n,a,empt);
        if(!bl){cout<<"No\n";}
        else{
            cout<<"Yes\n";
            for(auto y:ans)cout<<y<<' ';
            cout<<endl;
        }
        while(ans.size())ans.pop_back();
        while(a.size())a.pop_back();
        while(b.size())b.pop_back();
    }
    }


    if(c==3){
        while(t--){
            cin>>n>>m;long long sum,a,b;
            for(long long i=1;i<=n;i++){cin>>a;sum^=a;}
            cin>>b;
            if(sum!=b)cout<<"No\n";
            else{
                for(long long i=1;i<=n-m;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }
        }
    }
    if(c==4){
        while(t--){
             cin>>n>>m;long long x,y;bl=false;
            for(long long i=1;i<=n;i++){cin>>num;a.push_back(num);}
            cin>>x>>y;
            a.push_front(-1);b.push_front(-1);
            xa[0]=xb[n+1]=0;
            for(long long i=1;i<=n;i++)xa[i]=xa[i-1]^a[i];
            for(long long i=n;i>=1;i--)xb[i]=xb[i+1]^a[i];
            for(long long i=1;i<n;i++){
                for(long long j=n+1;j>=i+1;j--){
                    if(((x==(xa[i]^xb[j]))&&(y==(xa[n]^xa[i]^xb[j])))||((y==(xa[i]^xb[j]))&&(x==(xa[n]^xa[i]^xb[j])))){
                       // cout<<((x==xa[i]^xb[j]&&y==(xa[n]^xa[i]^xb[j]))||(y==xa[i]^xb[j]&&x==(xa[n]^xa[i]^xb[j])));
                       // cout<<i<<' '<<j<<' '<<(xa[i]^xb[j])<<' '<<(xa[n]^xa[i]^xb[j])<<endl;
                        //cout<<x<<' '<<y<<endl;
                        if(!(j==n+1&&i%2==1)){bl=true;
                        break;}
                    }
                }
            }
            if(bl)cout<<"Yes";
            else cout<<"No";
            cout<<endl;
            while(a.size())a.pop_back();
            while(b.size())b.pop_back();
        }
    }
    return 0;
}
