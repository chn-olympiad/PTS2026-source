#include<iostream>
#define int long long
using namespace std;
int c,t,n,k,pos[205];
bool f;
string s,path;
void dfs(int tmp,int idx){
    if(idx>tmp){
        bool flag=false;
        for(int i=1;i<=tmp-n+1;i++){
            for(int j=1;j<=n;j++){
                if(path[i+j-1]!=s[j-1])
                    break;
                if(j==n)
                    flag=true;
            }
        }
        if(!flag)
            return ;
        int cnt=0;
        for(int i=1;i<=tmp;i++){
            string pos;
            for(int j=1;j<=n;j++){
                pos+=path[i+j-1];
                if(pos<s)
                    cnt++;
                else
                    break;
                if(j==n)
                    cnt+=tmp-i-n+1;
            }
            if(cnt>k)
                break;
        }
        if(cnt==k){
            for(int i=1;i<=tmp;i++)
                cout<<path[i];
            cout<<endl;
            f=true;
        }
        return ;
    }
    path[idx]='0';
    dfs(tmp,idx+1);
    if(f)
        return ;
    path[idx]='1';
    dfs(tmp,idx+1);
    if(f)
        return ;
    return ;
}
bool Judge(string x){
    for(int i=0;i<x.length();i++)
        if(x[i]=='1')
            return false;
    return true;
}
void init(int n){
    for(int i=1;i<=200;i++){
        if(i<n)
            pos[i]=i*(i+1)/2;
        if(i==n)
            pos[i]=i*(i+1)/2-1;
        if(i>n)
            pos[i]=(2*i-n+2)*(n-1)/2;
    }
    return ;
}
void Print(int idx){
    if(k==0)
        return ;
    while(k>=pos[idx]){
        k-=pos[idx];
        for(int i=1;i<=idx;i++)
            cout<<0;
        if(k==0)
            return ;
        cout<<1;
    }
    Print(idx-1);
    return ;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        if(n>=2&&Judge(s)){
            init(n);
//            cout<<pos[5]<<" "<<pos[1]<<" "<<pos[2]<<endl;
            if(k<pos[n])
                cout<<"Impossible\n";
            else
                Print(200);
        }else if(n<=15&&k<=200){
            path.clear();
            f=false;
            for(int i=n;i<=16;i++){
                if(i==16){
                    cout<<"Impossible\n";
                    break;
                }
                dfs(i,1);
                if(f)
                    break;
            }
        }
    }
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
