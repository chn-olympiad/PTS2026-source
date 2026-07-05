#include<bits/stdc++.h>
using namespace std;
long long c,t,s[210],k,spa,sum,mochafr[32210],mochabh[32210],spb,fr,bh,now,mochalen,frlen,bhlen,gap,near[3010],tot[3010],kmax=3000,n,ls,len[3010],minlen,minid,spd,spc;
char al;
int main(){
    std::ios::sync_with_stdio(false);
    cin.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for(int i=1;sum<=3000;i++){
        for(int j=sum;j<=min(kmax,sum+i-1);j++){
            near[j]=sum;
        }
        sum+=i;
        tot[sum]=i;
    }
    /*for(int i=1;i<=10;i++){
        cout<<near[i]<<'\n';
    }*/
    /*for(int i=1;i<=3000;i++){
        cout<<tot[near[i]]<<' '<<near[i]<<'\n';
    }*/
    for(int i=1;i<=3000;i++){
        ls=i;
        while(ls!=0){
            len[i]+=tot[near[ls]]+1;
            ls-=near[ls];
        }
        //cout<<len[i]<<'\n';
    }
    sum=0;
    cin>>c>>t;
    if(c==10||c==11||c==12){
        spd=1;
    }
    if(c>=1&&c<=3){
        spc=1;
    }
    while(t--){
        spb=1;
        spa=1;
        fr=0;
        bh=0;
        frlen=0;
        bhlen=0;
        now=0;
        cin>>n>>k;
        mochalen=n;
        for(int i=1;i<=n;i++){
            cin>>al;
            if(al=='1') s[i]=1;
            else s[i]=0;
            if(s[i]==1) spa=0;
            else spb=0;
        }
        for(int i=1;i<=n;i++){
            for(int j=i;j<=n;j++){
                if(s[j]>s[j-i+1]){
                    break;
                }
                else now++;
            }
        }
        now--;
        //cout<<now<<'\n';
        if((n==1&&s[n]==0)||now>k){
            cout<<"Impossible\n";
            continue;
        }
        if(now==k){
            for(int i=1;i<=n;i++){
                cout<<s[i];
            }
            cout<<'\n';
            continue;
        }
        gap=k-now;
        if(spb!=1) spa=1;
        if(spa==1){
            for(int i=1;i<=n;i++){
                cout<<s[i];
            }
            minlen=60000;
            minid=1;
            for(int i=1;i<=gap/(n-1);i++){
                if(i+len[gap-i*(n-1)]<minlen&&tot[near[gap-i*(n-1)]]<n){
                    minlen=i+len[gap-i*(n-1)];
                    minid=i;
                }
            }
            gap-=minid*(n-1);
            for(int i=1;i<=minid;i++){
                cout<<0;
            }
            if(gap==0){
                cout<<'\n';
                continue;
            }

            while(gap!=0){
                cout<<1;
                mochalen++;
                now+=near[gap];
                for(int i=1;i<=tot[near[gap]];i++){
                    cout<<0;
                    mochalen++;
                }
                gap-=near[gap];
            }
            cout<<'\n';
            continue;
        }
        if(spb==1){
            for(int i=1;i<=tot[near[gap]];i++){
                cout<<0;
            }
            for(int j=1;j<=n;j++){
                cout<<s[j];
            }
            for(int i=1;i<=(gap-near[gap])/n;i++){
                cout<<0;
            }
            cout<<'\n';
        }
    }
    return 0;
}
/*
mocha-chan mocha-chan mocha-chan,mocha-chan mocha-chan mocha-chan,mocha-chan!
orz orz orz
watashi no mocha-chan ni kawara nai de!
watashi wa...bando,tanoshide omoda koto...ichido mo nai.
naze haruhikage ni yadano!
anata,mando subeniwa,kojibun koto bakari desuno ne.
saki,kowareso dakara.
soyorin love!
ningen ni,naridai desuwa--!
can kao wen xian quan ren shi de zhe bei zi you le.
guan zhu millsage xie xie miao,zhi chi kishikaisen xie xie miao.
*/
