#include<bits/stdc++.h>
#define int long long
#define N 100000
#define M 2000
using namespace std;
int c,n,m,uu,uv,ox,oy,s,t,R,tot=0,val[N+5],f[N+5],com[M+5][M+5],ans,root,cnt,us[N+5];
vector<int>edge[N+5],E[N+5];
int read(){
    int f=1,g=0;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while('0'<=ch&&ch<='9'){
        g=g*10+ch-'0';
        ch=getchar();
    }
    return f*g;
}
void print(int x){
    if(x<0){
        putchar('-');
        x*=-1;
    }
    if(x>9)print(x/10);
    putchar(x%10+'0');
    return;
}
int compare(int x,int y){//if(x==0&&y==1)cout<<"siz="<<E[0].size()<<" "<<E[0][0]<<"\n";
    if(com[x][y])return com[x][y];
    if(x==y)return com[x][y]=2;
    
    for(int i=0;i<min(E[x].size(),E[y].size());i++){
        // exit(0);
        int u=compare(E[x][i],E[y][i]);
        if(u==1||u==3)return com[x][y]=u; 
    }
    if(E[x].size()==E[y].size())return com[x][y]=2;
    if(E[x].size()>E[y].size())return com[x][y]=1;
    return com[x][y]=3;
}
bool cmp(int x,int y){
    // cout<<"iedwhfiufjheiwf\n";
    return compare(x,y)==1;
}
void build(int x){
    
    if(x==root&&edge[x].size()==0||x!=root&&edge[x].size()==1)val[x]=0;
    else val[x]=++tot;
    // cout<<"val["<<x<<"]="<<val[x]<<"\n";
    for(int i:edge[x]){
        if(i==f[x])continue;
        f[i]=x,build(i);
        // if(val[x]==0){
        //     cout<<"wrong\n";
        //     exit(0);
        // }
        E[val[x]].push_back(val[i]);
        // cout<<"i="<<i<<" val[i]="<<val[i]<<"<<"\n";
        com[val[x]][val[i]]=1,com[val[i]][val[x]]=3;
    }
    // if(E[val[x]].begin()==E[val[x]].end())cout<<" fiehfue3wuifhwufhewuifhfhuiwehfuierhfuiewduifohewdufhdewf\n";
    sort(E[val[x]].begin(),E[val[x]].end(),cmp);
    
    // cout<<"x="<<x<<" siz="<<edge[x].size()<<" val="<<val[x]<<":";
    // for(int i:E[val[x]])cout<<i<<" ";
    // cout<<"\n"<<root<<" "<<(x!=root&&edge[x].size()==1) <<"\n";
    // cout<<compare()
    us[++cnt]=x;
    return;
}
void Com(int x){
    // cout<<"x="<<x<<"\n";
    for(int i:edge[x]){
        if(i==f[x])continue;
        Com(i);
    }
    // cout<<"2x="<<x<<"\n";
    for(int i=1;i<=n;i++)compare(val[x],val[us[i]]);//,cout<<"x="<<x<<" y="<<us[i]<<" com="<<compare(val[x],val[us[i]])<<"\n";
    return;
}
main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    // int uuu[3]={0,1,2};
    // sort(uu+1,uu+2);
    // sort(uuu+0,uuu+2,cmp);
    c=read(),n=read();
    // cout<<"n="<<n<<"\n";
    for(int i=1;i<n;i++){
        uu=read(),uv=read();
        edge[uu].push_back(uv);
        edge[uv].push_back(uu);
    }
    if(c==1){
        for(int i=1;i<=n;i++){
            if(edge[i].size()==n-1)root=i;
        }
    }
    m=read();
    for(int i=1;i<=m;i++){
        s=read(),t=read(),ox=read(),oy=read(),R=read();
        if(c==1){
            int uuu[3]={},vvv[3]={};
            if(ox==0)uuu[0]=s;
            else{
                if(s==t)uuu[0]=s;
                else if(t==root||s==root)uuu[0]=s,uuu[1]=t;
                else uuu[0]=s,uuu[1]=root,uuu[2]=t;
            }
            if(oy==0)vvv[0]=t;
            else{
                if(s==t)vvv[0]=s;
                else if(t==root||s==root)vvv[0]=s,vvv[1]=t;
                else vvv[0]=s,vvv[1]=root,vvv[2]=t;
            }
            ans=0;
            for(int i=0;i<3&&uuu[i];i++){
                for(int j=0;j<3&&vvv[j];j++){
                    int ii=uuu[i],jj=vvv[j];
                    if(ii==root&&jj==root)ans+=(1<=R);
                    else if(ii==root&&jj!=root)ans+=(2<=R);
                    else if(ii!=root&&jj==ii)ans+=(1<=R);
                    else if(ii!=root&&jj==root)ans+=(2<=R);
                    else if(ii!=root)ans+=(3<=R);
                }
            }
            print(ans),putchar('\n');
            continue;
        }
        // cout<<"i="<<i<<"\n";
        for(int j=0;j<=tot;j++){
            E[j].resize(0);
            for(int k=0;k<=tot;k++)com[j][k]=0;
        }
        tot=f[s]=cnt=0,ans=1,root=s;
        // exit(0);
        build(s),Com(s);
        // exit(0);
        for(int j=1;j<=n;j++)ans+=(compare(val[t],val[j])==3);//,cout<<"j="<<j<<" com="<<compare(val[t],val[j])<<"\n";
        print(ans<=R),putchar('\n');
    }
    return 0;
}