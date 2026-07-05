#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
int a[1001];
string s;
void cb(){
    int t=s.size();
    int x=a[t]-1;
    if(k<x)printf("Impossible");
    else{
        int w=a[t-1]-t+1;
        int p=(k+w)/(t-1);
        int q=k-p*(t-1)+w;
        while(p--)printf("0");
        for(int i=1000;i>=1;i--){
            if(q==0)break;
            while(a[i]<=q){
                q-=a[i];
                printf("1");
                for(int j=1;j<=i;j++)printf("0");
            }
        }
    }
}
void cc(){
    int t=s.size();
    int x=a[t]-1;
    if(k<x)printf("Impossible");
    else{
        int p=k-x,q=0,tt=t;
        while(p>q){
            tt++;
            q+=tt;
        }
        if(p<q)q-=tt,tt--,p-=q;
        int u=tt-t,v=0;
        while(p>0){
            p-=u;
            v++;
        }
        if(p<0)p+=u,v--;
        int w=0;
        while(true){
            tt--;
            p+=v;
            p-=u;
            w++;
            if(p%(tt-t)==0)break;
        }
        for(int i=t;i<tt;i++){
            printf("0");
        }
        cout<<s;
        for(int i=1;i<=v;i++){
            printf("1");
        }
        while(p>0){
            p-=tt-t;
            printf("1");
        }
        for(int i=1;i<w;i++){
            printf("0");
        }
    }
}
void cd(int cnt0,int cnt1){
    if(k<cnt1+a[cnt0])printf("Impossible");
    else{
        k-=cnt1+a[cnt0];
        int w=0,v=0;
        while(k>0){
            k-=++cnt0;
            w++;
        }
        if(k<0)k+=--cnt0,w--;
        while(k>0){
            k-=w;
            v++;
        }
        while(w--)
            printf("0");
            cout<<s;
            while(v--)
            printf("1");
    }
}
void check(string s){
    int cnt0=0,cnt1=0;
    for(int i=0;i<s.size();i++){
        if(s[i]=='0')cnt0++;
        if(s[i]=='1')cnt1++;
    }
    if(cnt0==0)cc();
    else if(cnt1==0)cb();
    else if(c>=10&&c<=12)cd(cnt0,cnt1);
    else cout<<"Impossible";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for(int i=1;i<=1000;i++)a[i]=i+a[i-1];
    cin>>c>>t;
    while(t--){
        scanf("%d%d",&n,&k);
        cin>>s;
        check(s);
        cout<<"\n";
    }
    return 0;
}
