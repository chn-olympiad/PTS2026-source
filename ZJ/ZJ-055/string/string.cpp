
#include<bits/stdc++.h>
using namespace std;
int tp,T,n,m,w[205],t[200005];char s[205];
bool check(int len){
    int flag=0,sum=0;
    for(int i=0;i<len;i++){
        for(int j=i;j<len;j++){
            if(t[j]<w[j-i]){
                sum+=len-j;break;
            }
            if(t[j]>w[j-i])break;
            if(j-i+1==n){flag=1;break;}
            sum++;
        }
    }
    //cout<<flag<<" "<<sum<<endl;
    //if(len==3&&flag&&sum==m){cout<<flag<<" "<<sum<<" ";for(int i=0;i<len;i++)cout<<t[i];cout<<endl;}
    return flag&&sum==m;
}
bool check1(){
    for(int i=0;i<n;i++)if(w[i])return 0;
    return 1;
}
bool check2(){
    for(int i=0;i<n;i++)if(!w[i])return 0;
    return 1;
}
int calc(int i){
    return (n-1)*max(0,i-n+1)+(min(n-1,i)+1)*min(n-1,i)/2;
}
void solve(){
    cin>>n>>m>>s;for(int i=0;i<n;i++)w[i]=s[i]=='1';
    if(tp>=1&&tp<=3){
        for(int i=n;i<=15;i++){
            for(int s=0;s<(1<<i);s++){
                for(int j=0;j<i;j++)t[j]=(s>>j)&1;
                if(check(i)){
                    for(int j=0;j<i;j++)cout<<t[j];cout<<endl;
                    return;
                }
            }
        }
        cout<<"Impossible"<<endl;return;
    }
    if(check2()){
    pair<int,pair<int,int> >ans=make_pair(1e9,make_pair(1e9,1e9));
    for(int x=0;x<=200;x++){
        for(int y=0;y<=200;y++){
            for(int z=n;z<=200;z++)
            if((x+1+2*y+2*z)*x+y*(y+1)+2*(n-1)*(z-n+1)+n*(n-1)+2*y*(n-1)==m+m)ans=min(ans,make_pair(x+y+z,make_pair(z,x)));
        }
    }
    if(ans.first==1e9){
        cout<<"Impossible"<<endl;return;
    }
    for(int i=1;i<=ans.second.second;i++)cout<<'0';
    for(int i=1;i<=ans.second.first;i++)cout<<'1';
    for(int i=1;i<=ans.first-ans.second.first-ans.second.second;i++)cout<<'0';
    //for(int i=1;i<=ans.second.second;i++)t[i-1]=0;
    //for(int i=ans.second.second+1;i<=ans.second.second+ans.second.first;i++)t[i-1]=1;
    //for(int i=ans.second.second+ans.second.first+1;i<=ans.first;i++)t[i-1]=0;
    cout<<endl;//cout<<"check: "<<check(ans.first)<<endl;
    }
    if(check1()){
        if(m<calc(n)){
            cout<<"Impossible"<<endl;return;
        }
            //cout<<"test: "<<calc(334)<<endl;
        //int now=0,m2=m;vector<int>tmp;
        //while(m){
        //    int i=0;
        //    while(calc(i+1)<=m)i++;
        //    if(m==m2&&i<n){
        //        cout<<"Impossible"<<endl;return;
        //    }
        //    m-=calc(i);tmp.emplace_back(i);
        //    for(int j=0;j<i;j++)cout<<'0',t[now++]=0;
        //    if(m)cout<<'1',t[now++]=1;
        //}
        //cout<<endl;//cout<<"  "<<m<<endl;m=m2;
        //for(auto v:tmp)cout<<v<<" "<<calc(v)<<endl;
        //cout<<"check: "<<check(now)<<endl;
        static int f[2005],lst[2005];memset(f,0x3f,sizeof(f));memset(lst,0,sizeof(lst));
        f[0]=0;
        for(int i=n;i<=m;i++){
            for(int j=1;calc(j)<=i;j++){
                int c=j+(i>calc(j));
                if(f[i]>f[i-calc(j)]+c)lst[i]=j,f[i]=f[i-calc(j)]+c;
            }
        }
        int N=f[m],now=m,p=f[m]-1;
        while(now){
            for(int i=1;i<=lst[now];i++)t[p--]=0;
            now-=calc(lst[now]);if(now)t[p--]=1;
        }
        for(int i=0;i<N;i++)cout<<t[i];
        cout<<endl;
        return;
    }
}
signed main(){
    freopen("string.in","r",stdin);freopen("string.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>tp>>T;while(T--)solve();
}
