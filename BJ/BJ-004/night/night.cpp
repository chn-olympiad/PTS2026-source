#include<bits/stdc++.h>

using namespace std;
const int N=255;
int a[N],b[N];
template <class T>void read(T &x){
    int f=0;
    char c;
    x=0;
    while(!isdigit(c=getchar()))if(c=='-')f=1;
    x=c-'0';
    while(isdigit(c=getchar()))x=x*10+c-'0';
    if(f)x=-x;
    return;
}
int xx[N];
vector<int>opt;
void pint(){
    for(int i=0;i<(int)opt.size();i++){
        printf("%d ",opt[i]);
    }
    return;
}
void solve1(){
    int n,m;opt.clear();
    read(n);read(m);
    for(int i=1;i<=n;i++){
        read(a[i]);xx[i]=a[i];
    }
    for(int i=n;i;i--){
        xx[i]^=xx[i+1];
        //cout<<xx[i]<<endl;
    }
    int flag=-1;
    for(int i=1;i<=m;i++){
        read(b[i]);
        if(a[i]!=b[i]&&flag==-1)flag=i-1;
    }
    if(flag==-1){
        int sum=0;
        for(int i=m+1;i<=n;i++){
            sum^=a[i];
        }
        if(sum==0&&(n-m)%3==0){
            puts("Yes");
            for(int i=1;i<=(n-m)/3;i++){
                printf("2 2 1 ");
            }puts("");
            return;
        }
        puts("No");
    }
    int p=n,sum=0;
    for(int i=m;i>flag;i--){
        sum=a[p];
        int now=p;
        while(now-3>flag){
            sum^=a[now-1]^a[now-2]^a[now-3];
            now=now-3;
            //cout<<sum<<endl;
            if(sum==b[i])break;
        }
        if(sum==b[i]){
            for(int i=1;i<(p-now)/3;i++){
                //printf("2 2 1 ");
                opt.push_back(2);
                opt.push_back(2);
                opt.push_back(1);
            }
            //printf("2 2 ");
            opt.push_back(2);
            opt.push_back(2);
        }else {puts("No");return;}
        p=now-1;
    }
    if(p>flag){
        if((p-flag)%3==0){
            puts("Yes");
            pint();
            for(int i=1;i<=(p-flag)/3;i++){
                printf("2 2 1 ");
            }
        }else {
            puts("No");return;
        }
    }else puts("Yes"),pint();
    for(int i=1;i<=m-flag;i++){
        printf("1 ");
    }puts("");
    return;
}
void solve2(){
    int n,m;
    read(n);read(m);
    int sum=0;
    for(int i=1;i<=n;i++)read(a[i]),sum^=a[i];
    for(int i=1;i<=m;i++)read(b[i]),sum^=b[i];
    if(sum!=0){
        puts("No");
        return;
    }
    puts("Yes");
    for(int i=1;i<=n-m;i++){
        printf("1 ");
    }puts("");
}
deque<int>d;
void cr(){
    int z=d[d.size()-1]^d[d.size()-2];
    d.pop_back();d.pop_back();
    d.push_front(z);
}
void cl(){
    int z=d[0]^d[1];
    d.pop_front();d.pop_front();
    d.push_back(z);
}
void solve3(){
    int n,m;opt.clear();
    read(n);read(m);
    for(int i=1;i<=n;i++)read(a[i]);
    for(int i=1;i<=m;i++)read(b[i]);
    for(int i=0;i<(1<<(n-m));i++){
        for(int j=1;j<=n;j++){
            d.push_back(a[j]);
        }
        for(int j=0;j<(n-m);j++){
            if(i&(1<<j))cr();
            else cl();
            //for(int g=0;g<d.size();g++)cout<<d[g]<<" ";cout<<endl;
        }
        int flag=1;
        for(int j=0;j<m;j++){
            flag&=(d[j]==b[j+1]);
        }
        d.clear();
        if(flag){
            for(int j=0;j<(n-m);j++){
                opt.push_back((bool)(i&(1<<j))+1);
            }
            puts("Yes");
            pint();puts("");
            return;
        }
    }
    puts("No");
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    read(c);read(t);
    if(c>=7&&c<=11)while(t--)solve1();
    else if(c<=2)while(t--)solve3();
    else while(t--)solve2();
    return 0;
}