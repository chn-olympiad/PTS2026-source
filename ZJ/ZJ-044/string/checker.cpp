#include<bits/stdc++.h>
using namespace std;
const int xn=2e2+5;
int T,s[10],d[10],a[10][xn],b[1000005];char ch;
template<typename T>inline void read(T &n){
    T w=1;n=0;char ch=getchar();
    while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
    while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
    n*=w;
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("string2.in","r",stdin);
    read(T),read(T);
    for(int v=1;v<=T;v++){
        read(s[v]),read(d[v]);
        for(int g=1;g<=s[v];g++){
            ch=getchar();while(ch!='1'&&ch!='0')ch=getchar();
            a[v][g]=ch&1;
        }
    }
    fclose(stdin);
    freopen("string.out","r",stdin);
    for(int v=1;v<=T;v++){
        ch=getchar();while(ch!='1'&&ch!='0'&&ch!='I')ch=getchar();
        if(ch=='I')continue;int f=0;
        while(ch=='1'||ch=='0')b[++f]=ch&1,ch=getchar();
        bool t=0;int kp=0;
        for(int g=1;g<=f;g++){
            for(int h=1;h<=f-g+1;h++)if(h<=s[v]&&b[g+h-1]<a[v][h]){kp+=f-g+1-h+1;break;}else if(h<=s[v]&&b[g+h-1]>a[v][h])break;
            else if(h==s[v]){t=1;break;}else kp++;
        }
        if(!t||kp!=d[v]){cout<<"WA on test"<<v<<'\n';exit(0);}
        cout<<v<<' '<<f<<'\n';
    }
    cout<<"AC\n";
    return 0;
}