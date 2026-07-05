//15pts
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){

    return;
}
/*int check(int l,int r,int targ){
    for(int i=l;i<=r;i++){
        if(q[l][i]!=targ)
            return i;
    }
    return -1;
}*/
/*vector<int> search(int l,int r){

}*/
std::vector<int> perm(int n){
    vector<int>a(n);
    int q[15][15];
    for(int i=0;i<=n-1;i++)
        a[i]=i;
    for(int i=0;i<n;i++)
        for(int j=i;j<n;j++)
            q[i][j]=query(i,j);
    
    do{
        bool flag=1;
        int minn=0x7ffffff;
        for(int i=0;i<n&&flag;i++)
            for(int j=i;j<n&&flag;j++){
                int t[10],cnt=0,cur;
                for(int k=i;k<=j;k++)
                    t[cnt++]=a[k];
                sort(t,t+j-i+1);
                if(t[0]!=0) cur=0;
                else{
                    bool f=0;
                    for(int s=1;s<cnt;s++)
                        if(t[s]!=t[s-1]+1){cur=t[s-1]+1;f=1;break;}
                    if(!f) cur=t[cnt-1]+1;
                }
                if(cur!=q[i][j]) {flag=0;break;}
            }
        if(flag) return a;
    } while(next_permutation(a.begin(),a.begin()+n));
}
/*
考场上的一点感想：
    这个输入法怎么这么难用，merde vous
    So I decide to write in Eng.:)
    This is the first time I come to the United Provincial Team Elemation Race(Lined)AHOI,
    To be honest,it's my dream to go to AHOI when I was in primary school,however,as a senior
    high stu now,I don't think AHOI is very interesting.In my childhood,I begin to touch
    programming,and soon fall love in its fun.Also,Luogu is very misterious to me then.I know
    lotssss of things on it,which directly lead me into ACGN world.Learning programming gives
    me lots of liberty to use my computer,surfing on the Internet.I can even say that this
    changes me entirely,without this,maybe I would be just a normal and boring student,a
    "Good Kid" now.Oh,its too far from the main subject.Oier(maybe add ICPCer) is a really small
    and very professional group,our manner,word,and so on are very different on our private and 
    professional online environment,so it will become very strange when Oiers meets outline.
    Luogu is full of many subcultures,especially erciyuan(Lined)anime cultures,so the difftrence
    between online et real world is definitly huge.When I see the greatest Oiers in AH today,
    I just think most of them look normall,even common,despite from the my thought of Dalaos
    when I was a kid.Of course,Another important reason I feel bored is I can't solve any problems,
    They're too difficult to be.D1 is 1purple 2Black,I dont thik D2 will be more OK.Bloody hell,
    why this cute race added 15 mins?!I'm fed up with it!5.25 HOURS!I saw that many people havn't
    been typing about half hours ago,but there are still some Dalaos battling with their code.
    Who on my front-right is typing like a printer,The 15 mins maybe important for him.I have 
    another interesting discovery:I'm the only person who use the vscode and terminal but can't
    solve any problems.Now turn into the main topic.The gone of the waterflowing area on Luogu
    is really a shame.I'd had many joyful time on from it,especially many memorable summer
    vacations.but now it's over,I get into the boring senior high too.
    "Et ca ne changer,jamais,jamais"
    In my mind,programming is always connect with the free and relaxing holidays,the curiousity
    and discoveries,like <Sakkijareven Pollka>.
    The race is coming into the end.Just 6 mins remains.Whatever,this is a really amazing 
    experience because I have a 2.5 days freetime away from school.Although my home is near to
    Wuhu,come here and play really FREELY isn't bad.It's time to say farewell.
                                                                                Corium
                                                                                At AHOI 
*/