#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,ans1=1000000,flag=0,kp[205],kp1[205]={},ans2[205]={};
char s[205],s1[2005],ans[2005],s2[2005];
bool check(long long l,long long r){
    if(r-l+1>=n){
        for(int j=l;j<=r;j++){
            if(s1[j]>s[j-l+1]){
                return false;
            }else if(s1[j]==s[j-l+1]){
                continue;
            }else{
                return true;
            }
        }
        return false;
    }else{
        for(int j=l;j<=r;j++){
            if(s1[j]>s[j-l+1]){
                return false;
            }else if(s1[j]==s[j-l+1]){
                continue;
            }else{
                return true;
            }
        }
        return true;
    }
}
bool check1(long long l,long long r){
    if(r-l+1>=n){
        for(int j=l;j<=r;j++){
            if(s2[j]>s[j-l+1]){
                return false;
            }else if(s2[j]==s[j-l+1]){
                continue;
            }else{
                return true;
            }
        }
        return false;
    }else{
        for(int j=l;j<=r;j++){
            if(s2[j]>s[j-l+1]){
                return false;
            }else if(s2[j]==s[j-l+1]){
                continue;
            }else{
                return true;
            }
        }
        return true;
    }
}
void dfs(long long g){
    if(g>16){
        return;
    }
    long long cnt=0;
    for(int l=1;l<=g;l++){
        for(int r=l;r<=g;r++){
            if(check(l,r)){
                cnt++;
            }
        }
    }
    if(cnt==k){
        if(ans1>g){
            ans1=g;
            for(int i=1;i<=g;i++){
                ans[i]=s1[i];
            }
            flag=1;
        }
        return;
    }
    s1[g+1]='0';
    dfs(g+1);
    s1[g+1]='1';
    dfs(g+1);
}
void dfs1(long long g){
    if(g<11){
        return;
    }
    long long cnt=0;
    for(int l=g;l<=16;l++){
        for(int r=l;r<=16;r++){
            if(check1(l,r)){
                cnt++;
            }
        }
    }
    if(cnt==k){
        if(ans1>17-g){
            ans1=17-g;
            for(int i=g;i<=16;i++){
                ans[i]=s2[i];
            }
            flag=2;
        }
        return;
    }
    s2[g-1]='0';
    dfs1(g-1);
    s2[g-1]='1';
    dfs1(g-1);
}
void print1(long long p){
    for(int j=1;j<=p;j++){
        printf("0");
    }
    for(int j=15;j>=1;j--){
        if(ans2[j]==1){
            printf("1");
            for(int s=1;s<=j;s++){
                printf("0");
            }
        }

    }
    cout<<endl;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    for(int i=1;i<=t;i++){
		ans1=1000000;
        scanf("%d%d",&n,&k);
        for(int j=1;j<=n;j++){
            cin>>s[j];
            s1[j]=s[j];
            s2[16-n+j]=s[j];
        }
        if(n<=15&&k<=200){
            dfs(n);
            dfs1(17-n);
            if(ans1==1000000){
                printf("Impossible");
                cout<<endl;
            }else{
                if(flag==1){
                    for(int j=1;j<=ans1;j++){
                        printf("%c",ans[j]);
                    }
                    cout<<endl;
                }else if(flag==2){
                    for(int j=17-ans1;j<=16;j++){
                        printf("%c",ans[j]);
                    }
                    cout<<endl;
                }
            }
        }else{
            long long sum=n*(n+1)/2-1;
            if(sum>k){
                printf("Impossible");
                cout<<endl;
            }else if(sum==k){
                for(int j=1;j<=n;j++){
                    printf("%c",s[j]);
                }
                cout<<endl;
            }else{
                if((k-sum)%(n-1)==0){
                   for(int j=1;j<=n;j++){
                        printf("%c",s[j]);
                   }
                   long long tp=(k-sum)/(n-1);
                   for(int j=1;j<=tp;j++){
                        printf("0");
                   }
                   cout<<endl;
                }else{
                    long long cnt=0,ans3=1e7,tpp=k,de=0,ans4;
                    kp[1]=1,kp[2]=3,kp[3]=6,kp[4]=10,kp[5]=15,kp[6]=21,kp[7]=28,kp[8]=36,kp[9]=45,kp[10]=55,kp[11]=66,kp[12]=78,kp[13]=91,kp[14]=105,kp[15]=120;
                    cnt=(k-sum)/(n-1)+n;
                    tpp=tpp-sum-(k-sum)/(n-1)*(n-1);
                    while(tpp!=0){
                        for(int j=15;j>=1;j--){
                            if(tpp>=kp[j]){
                                tpp-=kp[j];
                                kp1[j]=1;
                                de+=(1+j);
                            }
                        }
                    }
                    if(ans3>cnt+de){
                        ans3=cnt+de;
                        ans4=cnt;
                        for(int j=1;j<=15;j++){
                            ans2[j]=kp1[j];
                            kp1[j]=0;
                        }
                    }
                    cnt=(k-sum)/(n-1)+n-1,tpp=k;
                    tpp=tpp-sum-(k-sum)/(n-1)*(n-1)+n-1,de=0;
                    while(tpp!=0){
                        for(int j=15;j>=1;j--){
                            if(tpp>=kp[j]){
                                tpp-=kp[j];
                                kp1[j]=1;
                                de+=(1+j);
                            }
                        }
                    }

                    if(ans3>cnt+de){
                        ans3=cnt+de;
                        ans4=cnt;
                        for(int j=1;j<=15;j++){
                            ans2[j]=kp1[j];
                            kp1[j]=0;
                        }
                    }
                    cnt=(k-sum)/(n-1)+n-2,tpp=k;
                    tpp=tpp-sum-(k-sum)/(n-1)*(n-1)+2*n-2,de=0;
                    while(tpp!=0){
                        for(int j=15;j>=1;j--){
                            if(tpp>=kp[j]){
                                tpp-=kp[j];
                                kp1[j]=1;
                                de+=(1+j);
                            }
                        }
                    }
                    if(ans3>cnt+de){
                        ans3=cnt+de;
                        ans4=cnt;
                        for(int j=1;j<=15;j++){
                            ans2[j]=kp1[j];
                            kp1[j]=0;
                        }
                    }
                    cnt=(k-sum)/(n-1)+n-3,tpp=k;
                    tpp=tpp-sum-(k-sum)/(n-1)*(n-1)+3*n-3,de=0;
                    while(tpp!=0){
                        for(int j=15;j>=1;j--){
                            if(tpp>=kp[j]){
                                tpp-=kp[j];
                                kp1[j]=1;
                                de+=(1+j);
                            }
                        }
                    }
                    if(ans3>cnt+de){
                        ans3=cnt+de;
                        ans4=cnt;
                        for(int j=1;j<=15;j++){
                            ans2[j]=kp1[j];
                            kp1[j]=0;
                        }
                    }
                    print1(ans4);
                }
            }
        }
    }
    return 0;
}
