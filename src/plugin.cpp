#include "arena.hpp"
using namespace kh;
namespace {
Run run;
Arena arena;
Meta meta;
std::string profileFile;
bool lobby=false,probe=false;
int minutes=20,limit=8,display=0,choiceTime=0;
u32 room=0,hero=0;

void saveMeta(){
    auto tmp=profileFile+".tmp";
    auto file=std::fopen(tmp.c_str(),"w");
    if(!file){log("cannot save meta");return;}
    bool ok=std::fprintf(file,"KHS1 %d %d %d %d\n",meta.bank,meta.record,meta.unlocked,meta.gear)>0;
    if(std::fclose(file)||!ok||!MoveFileExA(tmp.c_str(),profileFile.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
        log("meta write failed");
}
void loadMeta(){
    profileFile=folder+"Survivors.sav";
    if(auto f=std::fopen(profileFile.c_str(),"r")){
        Meta m;
        if(std::fscanf(f,"KHS1 %d %d %d %d",&m.bank,&m.record,&m.unlocked,&m.gear)==4&&
           m.bank>=0&&m.bank<=10000000&&m.record>=0&&m.record<=1000000000&&
           (m.unlocked==1||m.unlocked==3||m.unlocked==7)&&m.gear>=0&&m.gear<=2&&(m.unlocked&(1<<m.gear))) meta=m;
        else log("invalid local meta");
        std::fclose(f);
    }
}
void finish(const Scene* scene,const char* why,bool rewards=true){
    if(scene) arena.purge(*scene);
    if(!probe&&rewards){
        meta.reward(run.kills,run.score,run.elites);saveMeta();
    }
    log("end %s time=%d kills=%d points=%d rank=%d",why,run.elapsed,run.kills,run.score,meta.rank());
    for(int i=0;i<spells;++i) if(run.hits[i]) log("%s strikes=%d observedDamage=%d",book[i].name,run.hits[i],run.damage[i]);
    if(scene) info("%s   KOs %d   Score %d\nMeta %d   Record %d",why,run.kills,run.score,meta.rank(),meta.record);
    arena={};run.phase=Phase::Over;probe=lobby=false;
}
void offer(){
    auto c=run.choices[run.cursor];
    info("Level %d   %d/3   %s   Rank %d to %d\nReroll %d   Banish %d",run.level,run.cursor+1,
         perk(c.id),run.rank[c.id],std::min(8,run.rank[c.id]+c.quality),run.rerolls,run.banishes);
}
void showLobby(){
    info("Survivors   %d min   %s   Meta %d\nDown start   X spawn test",minutes,gearName[meta.gear],meta.rank());
}
void start(const Scene& s,bool single){
    run.begin(GetTickCount(),minutes,meta);
    hero=s.player.handle;arena={};arena.anchor=s.player.pos;
    probe=single;display=choiceTime=0;lobby=false;
    log("start room=%x minutes=%d cap=%d probe=%d at %.1f %.1f %.1f",s.room,minutes,limit,probe,
        arena.anchor.x,arena.anchor.y,arena.anchor.z);
}
void play(const Scene& s,Controls c,int dt){
    if(!run.running()&&run.phase!=Phase::Victory){
        if(c.toggle){
            if(s.room!=0x0204&&s.room!=0x1104){info("Visit The Great Maw");return;}
            if(at<Ptr>(0x2A0FF68)||s.count){info("Clear the area and finish the mission first");return;}
            lobby=!lobby;
            if(lobby) showLobby();else info("Survivors closed");
            return;
        }
        if(!lobby) return;
        if(c.cancel){lobby=false;return;}
        if(c.next||c.prev){meta.cycle();showLobby();}
        if((c.accept||c.aux)&&!s.count&&!at<Ptr>(0x2A0FF68)) start(s,c.aux);
        return;
    }
    if(c.toggle||c.cancel||arena.error){finish(&s,arena.error?"Spawn failed":"Stopped",false);return;}
    if(run.phase==Phase::Victory){
        if(c.accept){run.extend();info("Endless");}
        else if((choiceTime-=dt)<=0) finish(&s,"Victory");
        return;
    }
    Scene targets{};
    bool wasOffer=run.phase==Phase::Offer;
    arena.update(run,s,dt,targets);
    if(arena.error){finish(&s,"Check spawn log",false);return;}
    if(probe){
        run.advance(dt);
        if(!run.created) arena.spawn(run,s,1,dt);
        if(run.kills||run.elapsed>=30000) finish(&s,run.kills?"One KO confirmed":"Probe ended",false);
        else if((display-=dt)<=0){info("Spawn test   Active %d   KOs %d",targets.count,run.kills);display=3000;}
        return;
    }
    if(run.phase==Phase::Offer){
        if(!wasOffer){choiceTime=8000;offer();return;}
        if(c.prev||c.next){
            do {run.cursor=(run.cursor+(c.prev?2:1))%3;} while(run.choices[run.cursor].id<0);
            offer();
        }else if(c.aux||c.extra){
            if(c.aux) run.reroll();else run.banish();
            choiceTime=8000;offer();
        }else if(c.accept||(choiceTime-=dt)<=0){
            run.choose();
            if(run.phase==Phase::Offer){choiceTime=8000;offer();}
            display=0;
        }
        return;
    }
    run.advance(dt);
    if(run.phase==Phase::Victory){
        arena.purge(s);
        choiceTime=10000;
        info("Victory   Down for Endless\nResults in 10 seconds");return;
    }
    arena.spawn(run,s,limit,dt);
    run.attack(targets,dt,[&](const Actor& e,int id,int slot){
        if(!supported||!current(e)) return false;
        int before=read<int>(e.sheet);
        if(!hit(s,e,id)) return false;
        if(accessible(e.ptr,0xA98)&&sheetValid(e.sheet)&&read<Ptr>(e.ptr+0x5C0)==e.sheet){
            int after=read<int>(e.sheet);
            int loss=before-std::clamp(after,0,before);
            run.damage[slot]=std::min(1000000000,run.damage[slot]+loss);
        }
        return true;
    });
    if(c.status||(display-=dt)<=0){
        int sec=(run.endless?run.elapsed:run.duration-run.elapsed)/1000;
        info("%d:%02d   Lv %d   XP %d/%d\nFoes %d   KOs %d   Score %d",sec/60,sec%60,
            run.level,run.xp,run.need(),targets.count,run.kills,run.score);
        log("pool free=%d cost=%.1f/%.1f created=%d",at<int>(0x2A23950),at<float>(0x2A0F830),
            at<float>(0x2A0F7DC),run.created);
        display=5000;
    }
}
void tick(){
    static auto last=GetTickCount64();
    auto now=GetTickCount64();
    int dt=int(std::min<ULONGLONG>(now-last,100));last=now;
    Scene s{};
    auto state=capture(s);
    static int prev=-1;
    auto c=keys(true);
    if(prev!=int(state)||s.room!=room||(!active&&c.toggle)){
        log("state=%d room=%04x foes=%d free=%d used=%.1f capacity=%.1f mission=%d",int(state),
            s.room,s.count,at<int>(0x2A23950),at<float>(0x2A0F830),at<float>(0x2A0F7DC),!!at<Ptr>(0x2A0FF68));
        prev=int(state);
    }
    bool started=run.running()||run.phase==Phase::Victory;
    bool dead=started&&state!=State::Away&&at<int>(0x2A23598)<=0;
    if(s.room!=room||state==State::Away||dead||at<Ptr>(0x2A0FF68)||
       (started&&state==State::Ready&&hero!=s.player.handle)){
        if(started) finish(nullptr,dead?"Defeat":"Interrupted",dead);
        room=s.room;lobby=false;
        return;
    }
    if(active&&state==State::Ready) play(s,c,dt);
}
}
extern "C" {
__declspec(dllexport) int KAPI_TargetGame=2;
__declspec(dllexport) int KAPI_MinimumVersion=2;
__declspec(dllexport) int KAPI_Priority=9;
__declspec(dllexport) const char* KAPI_BinaryLabels="BeZide93.Survivors";
__declspec(dllexport) bool KAPI_Initialize(const char* root){
    setup(root,"Survivors");
    supported=supported&&arenaProfile();log("arena profile=%d",supported);
    minutes=std::clamp(option("Minutes",20),1,20);
    limit=std::clamp(option("MaxEnemies",8),1,24);
    loadMeta();return true;
}
__declspec(dllexport) void KAPI_Execute(){
    if(!supported) return;
    __try {tick();}
    __except(EXCEPTION_EXECUTE_HANDLER){supported=false;log("game callback fault %08lx; disabled",GetExceptionCode());}
}
}
