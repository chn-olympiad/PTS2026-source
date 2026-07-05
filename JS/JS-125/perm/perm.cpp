#include<bits/stdc++.h>
#include"perm.h"
#define pb push_back
void init(int c, int t){
    return;
}
int Qs_bf[15][15],ans_bf[15],f_bf[15];
std::vector<int>res_bf;
std::vector<int>perm_bf(int n){
    for(int i=0;i<n;i++){
        f_bf[i]=0;
        ans_bf[i]=-1;
    }
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            Qs_bf[i][j]=query(i,j);
    ans_bf[0]=Qs_bf[1][n-1];
    ans_bf[n-1]=Qs_bf[0][n-2];
    f_bf[ans_bf[0]]=1;
    f_bf[ans_bf[n-1]]=n;
    int l=n+1,r=0;
    for(int i=0;i<n;i++){
        if(f_bf[i]){
            l=std::min(f_bf[i],l);
            r=std::max(r,f_bf[i]);
            continue;
        }
        if(l==n+1&&r==0){
            for(int j=1;j<n;j++)
                if(Qs_bf[j][n-1]==0){
                    f_bf[0]=j;
                    ans_bf[j-1]=0;
                    l=std::min(f_bf[i],l);
                    r=std::max(r,f_bf[i]);
                    break;
                }
        }
        else{
            if(Qs_bf[l-1][n-1]==i){
                for(int j=l-2;j>=0;j--)
                    if(Qs_bf[j][n-1]!=i){
                        f_bf[i]=j+1;
                        ans_bf[j]=i;
                        l=std::min(f_bf[i],l);
                        r=std::max(r,f_bf[i]);
                        break;
                    }
            }
            else if(Qs_bf[0][r-1]==i){
                for(int j=r;j<n;j++)
                    if(Qs_bf[0][j]!=i){
                        f_bf[i]=j+1;
                        ans_bf[j]=i;
                        l=std::min(f_bf[i],l);
                        r=std::max(r,f_bf[i]);
                        break;
                    }
            }
            else{
                for(int j=l;j<r-1;j++)
                    if(ans_bf[j]==-1){
                        f_bf[i]=j+1;
                        ans_bf[j]=i;
                        break;
                    }
            }
        }
    }
    res_bf.clear();
    for(int i=0;i<n;i++){
        res_bf.pb(ans_bf[i]);
        //std::cerr<<ans_bf[i]<<' ';
    }
    return res_bf;
}
int ans[30005],Qs_front[30005],Qs_back[30005],pos0;
std::vector<int>res;
std::vector<int>improved_bf_perm(int n){
    res.clear();
    for(int i=0;i<n;i++)
        ans[i]=-1;
    pos0=0;
    for(int i=n-2;i>=0;i--){
        Qs_front[i]=query(0,i);
        if(Qs_front[i]==0){
            pos0=i+1;
            break;
        }
    }
    ans[pos0]=0;
    int l=pos0,r=pos0;
    ans[n-1]=Qs_front[n-2];
    for(int i=1;i<=pos0;i++)
        Qs_back[i]=query(i,n-1);
    //std::cerr<<pos0<<'\n';
    if(pos0!=0)ans[0]=Qs_back[1];
    /*else{
        for(int i=1;i<n;i++){
            if(i==Qs_front[n-2]){
                r=n-1;
                continue;
            }
            if(i==1){
                for(int j=1;j<n;j++){
                    if(Qs_front[j]!=1){
                        ans[j]=1;
                        r=j;
                        break;
                    }
                }
            }
            else if(Qs_front[r]==i){
                for(int j=r;j<n;j++){
                    if(Qs_front[j]!=i){
                        ans[j]=i;
                        r=j;
                        break;
                    }                    
                }
            }
            else{
                for(int j=1;j<r;j++)
                    if(ans[j]==-1){
                        ans[j]=i;
                        break;
                    }
            }
        }
        for(int i=0;i<n;i++){
            res.pb(ans[i]);
            std::cerr<<(i==ans[i]);
            if(i!=ans[i])std::cerr<<i;
        }
        return res;
    }*/
    if(pos0==0)Qs_front[0]=1;
    if(pos0==n-1)Qs_back[n-1]=1;
    for(int i=1;i<n;i++){
        if(i==Qs_front[n-2]){
            r=n-1;
            continue;
        }
        if(pos0!=0&&i==Qs_back[1]){
            l=0;
            continue;
        }
        if(r!=n-1&&r!=n-2&&Qs_front[r]==i){
            //if(i==1)std::cerr<<"!";
            for(int j=r+1;j<n-1;j++)
                if(Qs_front[j]!=i){
                    ans[j]=i;
                    r=j;
                    break;
                }
        }
        else if(l!=0&&l!=1&&Qs_back[l]==i){
            for(int j=l-1;j>=1;j--)
                if(Qs_back[j]!=i){
                    ans[j]=i;
                    l=j;
                    break;
                }
        }
        else{
            for(int j=l+1;j<r;j++)
                if(ans[j]==-1){
                    ans[j]=i;
                    break;
                }
        }
    }
    //std::cerr<<(ans[1041]==1041);
    //std::cerr<<Qs_front[1];
    for(int i=0;i<n;i++){
        res.pb(ans[i]);
        //std::cerr<<(ans[i])<<" ";
    }
    return res;
}
std::vector<int>perm(int n) {
    if(n<=10)return perm_bf(n);
    else return improved_bf_perm(n);
}
/*
Why no Chinese!I'm not good at English!
"The youth is always at daytime and never stops,but...there won't ever be another summer like this one."
(Go and have a look in luogu,my personal introduction(name:__TLE__),and you will see the Chinese form of this)
"The brignt summer,which is kept in our memory,is somthing that all of us will never own again,
but I once spent it with you,perhaps...it can be thought as a kind of something that stays forever."
(from one book that I likes very much(the book which contains the first sentence in the end of its 
main story)(also the book which provides all the following sentences I writes),the final chapter of all the book,which is named "about forever")
"If you are people who are born to go forward together,you will never lose each other,whatever it happens."
"Why a person with weapons all over her will act to be so kind,just like she is really safe to others?""But...
acting like this will prevent her from finding people who are truly simliar to her,won't it?"
It's so hard to translate all these sentences into English!!!
Goodbye,World!
expected score:I don't know!
-----------------------------------------------------------------------------------------------------by ly
*/