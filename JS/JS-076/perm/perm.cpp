#include "perm.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
int q[15][15];
std::vector<int> perm(int n){
    std::vector<int> a;
    a.clear();
    for(int i=0;i<n;i++) a.push_back(i);
    for(int i=0;i<n;i++)
        for(int j=i;j<n;j++)
            q[i][j]=query(i,j);
    do{
        int flag=1;
        for(int i=0;i<n && flag;i++)
            for(int j=i;j<n;j++){
                int vis[15]={0},mex=0;
                for(int k=i;k<=j;k++) vis[a[k]]=1;
                for(int k=0;k<n;k++) if(!vis[k]){mex=k;break;}
                if(mex!=q[i][j]){flag=0;break;}
            }
        if(flag) return a;
    }while(next_permutation(a.begin(),a.end()));
    return a;
}
//why interaction?
//not gonna know how to use the template
//maybe ez 0pts:(
/*
I guess I should write something before the contest eventually ends.
Luogu/Bilibili: JQKLUMARKAR
Luogu uid:392844
Grade 10, JS-SZ.
Though I can't rank<=17, I think I've done my best.
(In the last 14 years the first NOIp/NOIP 1= in my school)
I don't if it would help in zong_ping or something.
My whk too bad to stay in class, I'm worried if I would leave my class and go to a lower level class :(
Anyway, OI for me is far more than an competition. It's partly my life.
But I have to leave...
I bet there are lots of people(like me)studying OI(or MO,PhO,ChO,BO...)not only for an award, but also the true love beneath the heart.
But who on earth world love whk? stronger_zui_ying or mental illness?
Gonna cry... not for sad, but for a goodbye.
Perhaps I will never forget the brilliant time I spend with OI.
(EXCEPT my classmate, who shows off everywhere(and got(0+0+0+20)in NOIP XD)
How will I survive after JSOI?
Maybe...
Arknights player, who really love shu.(shushukeai!)
Endfield player, but maybe not very often especially during school days()
Florr Player, starts on 2025.8.25, during OI(that makes sense XD)
sometimes MC or phigros but I am too noob.

Above may be the only(?that's a lot actually)entertainments before Gaokao.
And...
Good bye!
AFOed on 2026.3.8
*/

//PPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP
//PPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP
//PPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP
//PPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP
//PPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP
