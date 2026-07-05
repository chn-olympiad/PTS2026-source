/*
My English is very bad. Hope you can understand.

I don't know why this problem has to jiaohu. It's just a traditional problem. Maybe they can't use testlib.

Can chinese be saved? I don't know. I hope it won't make my code CE. So I only write it on this problem.
I didn't write on day1 because I had no time to waste. Today I don't have any idea even about brute force.
It maybe have some small mistakes. I want to be written on the mihuo actions show.

我常常追忆过去。

生命瞬间定格在脑海。我将背后的时间裁剪、折叠、卷曲，揉捻成天上朵朵白云。云朵之间亦有分别，积云厚重而卷云飘渺。
生命里震撼的场景掠过我的思绪便一生无法忘怀，而更为普通平常的记忆在时间的冲刷下只留下些许残骸。追忆宛如入梦，
太过清楚则无法愉悦自己的幻想，过分模糊却又坠入虚无。只有薄雾间的山水、面纱下的女子，那恰到好处的朦胧，才能满足
我对美的苛求。

追忆总在不经意间将我裹进泛黄的纸页里。分别又重聚的朋友、推倒又重建的街道，种种线索协助着我从一个具体的时刻出发，
沿时间的河逆流而上。曾经的日子无法重来，我只不过是一个过客，但我仍希望在每次追忆之旅中留下闲暇时间，感受尽可能
多的甜蜜。美好的时光曾流过我的身体，我便心满意足。

过去已经凝固，我带着回忆向前。只是时常疏于保管，回忆也在改变着各自的形态，这给我的追忆之旅带来了些许挑战。

我该在哪里停留？我问我自己。

Finished on 11:36.

昂首阔步的信念
卓尔不凡的理性
愈加善良的希望
生存下去的勇气
存在意义的憧憬
守护他人的决意
值得托付的信任

Finished on 11:53

我！不！会！被！遗！忘！
不！要！学！辐！光！说！话！

g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
./starmap
*/
#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

int __Case, __T;

void init(int _Case, int _T) {
  __Case = _Case, __T = _T;
}

void starmap(int n, int m, int k, int p, vector<int> edgeu, vector<int> edgev) {
  report(n * (n - 1) / 2);
}
