#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],b[N],c,t;
bool judge(int s){
    deque<int>dq;
    for(int i=1;i<=n;i++)
        dq.push_back(a[i]);
    for(int i=0;i<n-m;i++){
        if(s>>i&1){
            int x=dq.front();
            dq.pop_front();
            int y=dq.front();
            dq.pop_front();
            dq.push_back(x^y);
        }
        else{
            int x=dq.back();
            dq.pop_back();
            int y=dq.back();
            dq.pop_back();
            dq.push_front(x^y);          
        }
    }
    // cout<<"dq";
    // for(auto it:dq)
    //     cout<<it<<' ';
    // cout<<endl;
    auto it=dq.begin();
    // puts("OK");
    for(int i=1;i<=m;i++){
        if(*it++!=b[i]){
            // cout<<"fuck"<<i<<endl;
            return 0;
        }
    }
    return 1;
}
void doit(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<=m;i++)
        cin>>b[i];
    if(m==1){
        int s=0;
        for(int i=1;i<=n;i++)
            s^=a[i];
        if(s==b[1]){
           puts("Yes");
            for(int i=1;i<=n-m;i++)
                cout<<1<<' ';
            puts("");        
        }
        else puts("No");
        return;
    }
    if(m==2){
        int s=0;
        for(int i=1;i<=n;i++)
            s^=a[i];
        for(int l=0;l<=n;l++){
            for(int r=l+1;r<n;r++){
                int s1=0,s2=0;
                for(int i=l+1;i<=r;i++)
                    s1^=a[i];
                s2=s^s1;
                if(s1==b[1]&&s2==b[2]){
                    puts("Yes");
                    for(int i=1;i<=n-m;i++)
                        cout<<2<<' ';
                    puts("");
                }
                else if(s1==b[2]&&s2==b[1]){
                    puts("Yes");
                    for(int i=1;i<=n-m;i++)
                        cout<<1<<' ';
                    puts("");
                }
            }
        }
        puts("No");
        return;
    }
    if(n==m){
        bool flag=1;
        for(int i=1;i<=n;i++)
            if(a[i]!=b[i])flag=0;
        puts(flag?"Yes":"No");
        if(flag)puts("");
        return;
    }
    for(int s=0;s<(1<<(n-m));s++){
        if(judge(s)){
            puts("Yes");
            for(int i=0;i<n-m;i++)
                cout<<((s>>i&1)?1:2)<<' ';
            puts("");
            return;
        }
    }
    puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)doit();
    return 0;
}