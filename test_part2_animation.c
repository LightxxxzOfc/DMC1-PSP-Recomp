#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "motion_transition.h"
#define MAXV 15000
typedef struct {float x,y,z;} P;
#include "rig.h"
#include "pose_blend.h"
#include "rig_surface_foot.h"
static unsigned checks;
#define CK(x) do{++checks;if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);exit(1);}}while(0)
static unsigned readb(const char*p,void*b,unsigned cap){FILE*f=fopen(p,"rb");CK(f);unsigned n=fread(b,1,cap,f);CK(n&&feof(f));fclose(f);return n;}
static unsigned char alt[BANK_CAP];
static void loadrig(void){FILE*f=fopen("RIG.BIN","rb");CK(f);CK(!fseek(f,16,SEEK_SET));CK(fread(parents,1,NJ,f)==NJ&&fread(rigaux,1,NJ,f)==NJ&&fread(local,1,sizeof local,f)==sizeof local);fclose(f);init_bind();bank_size=readb("MOTION.BIN",bank,sizeof bank);gun_bank_size=readb("GUNMOT.BIN",gun_bank,sizeof gun_bank);}
static void rotation(unsigned j){P a={jr[j].a[0][0],jr[j].a[0][1],jr[j].a[0][2]},b={jr[j].a[1][0],jr[j].a[1][1],jr[j].a[1][2]},c={jr[j].a[2][0],jr[j].a[2][1],jr[j].a[2][2]};
 CK(surface_finite(jp[j]));CK(fabsf(norm(a)-1)<.001f&&fabsf(norm(b)-1)<.001f&&fabsf(norm(c)-1)<.001f);CK(fabsf(dot(a,b))<.001f&&fabsf(dot(b,c))<.001f&&fabsf(dot(c,a))<.001f);CK(dot(cross(a,b),c)>.999f);}
static void hands(void){static const unsigned joints[]={8,9,10,11,15,16,17,18,28,29};for(unsigned k=0;k<sizeof joints/sizeof *joints;k++){unsigned j=joints[k];rotation(j);CK(fabsf(norm(sub(jp[j],jp[parents[j]]))-norm(local[j]))<.01f);}}
static void catalog(void){unsigned clips=0,records=0,poses=0,mismatch=0;const int banks[]={0,1,2,3,4,5,7,8};
 for(unsigned k=0;k<sizeof banks/sizeof *banks;k++){int n=banks[k];const unsigned char*raw=bank;unsigned size=bank_size;
  if(n){char path[128];snprintf(path,sizeof path,"assets/weapons_original/PW%02X/motion_section.bin",n);size=readb(path,alt,sizeof alt);raw=alt;alternate_gun_bank=raw;alternate_gun_size=size;}
  unsigned count=r32(raw);unsigned bank_records=0;
  for(unsigned id=0;id<count;id++){AnimationClipView v;CK(animation_clip_view(raw,size,id,&v));CK(!animation_clip_view(raw,7,id,&(AnimationClipView){0}));unsigned virtual_id=n?215+id:id;unsigned samples;CK(motion_sequence(virtual_id,&samples)&&samples==v.samples);unsigned next=0;
   for(unsigned mask=1;mask<=0x8000;mask<<=1){unsigned begin,end;next=0;while(animation_flag_window(&v,mask,next,&begin,&end)){CK(begin>=next&&end>begin&&end<=samples);for(unsigned i=next;i<begin;i++)CK(!(animation_flags_at(&v,i)&mask));for(unsigned i=begin;i<end;i++)CK(animation_flags_at(&v,i)&mask);next=end;}for(unsigned i=next;i<samples;i++)CK(!(animation_flags_at(&v,i)&mask));}
   for(unsigned t=0;t<samples;t++){
    CK(animation_frame64_at(&v,t)==r16(v.sequence+4*t));
    if(n<=1&&motion_flag(virtual_id,t)!=animation_flags_at(&v,t))mismatch++;
    if(!rig_pose_fractional(virtual_id,(float)t,1)){fprintf(stderr,"decode failed bank %d clip %u sample %u\n",n,id,t);exit(1);}hands();poses++;
    if(t+1<samples){CK(rig_pose_fractional(virtual_id,t+.5f,1));hands();poses++;}
   }
   CK(!animation_flags_at(&v,samples));bank_records+=samples;clips++;
  }records+=bank_records;printf("PASS bank %02X: %u clips %u records\n",n,count,bank_records);
 }
 alternate_gun_bank=0;alternate_gun_size=0;CK(clips==455&&records==20214);printf("PASS %u source and fractional poses; %u legacy flags differ from raw for PL/PW01\n",poses,mismatch);
}
static void transitions(void){Game g={0};g.act=ROUNDTRIP;g.anim=193;MotionTransition m=motion_transition(&g,191,ROUNDTRIP,0);CK(m.source_ticks==15&&fabsf(m.seconds-.3f)<1e-6f);g.anim=192;m=motion_transition(&g,193,ROUNDTRIP,0);CK(m.source_ticks==6&&fabsf(m.seconds-.12f)<1e-6f);g.anim=191;CK(motion_transition(&g,160,SLASH,0).source_ticks==5);g.act=AIR_RAID;g.anim=74;m=motion_transition(&g,90,AIR_RAID,0);CK(m.source_ticks==60&&fabsf(m.seconds-1.2f)<1e-6f);g.anim=90;CK(motion_transition(&g,0,IDLE,0).seconds==0);g.act=HELM;g.anim=132;CK(motion_transition(&g,131,HELM,0).seconds==0);g.act=ROLL;g.anim=42;CK(motion_transition(&g,0,IDLE,0).source_ticks==10);g.act=JUMP;g.phase=1;g.anim=53;CK(motion_transition(&g,52,JUMP,0).seconds==0);g.act=SHOOT;g.anim=221;g.phase=1;CK(fabsf(motion_transition(&g,218,SHOOT,0).seconds-.028f)<1e-6f);
 for(unsigned i=0;i<266;i++)for(int a=0;a<=IDLE_GUN_SPIN;a++){g.anim=i;g.act=a;g.phase=0;m=motion_transition(&g,0,IDLE,0);CK(isfinite(m.seconds)&&m.seconds>=0&&m.seconds<=5.1f);}puts("PASS crossfade source counts, zero and long fades, port exceptions and bounds");}
static void roundtrip(void){for(unsigned hz=30;hz<=120;hz*=2)for(unsigned entry=0;entry<=3;entry+=3){Game g;reset_game(&g);g.weapon=WEAPON_ALASTOR;g.practice=1;for(unsigned i=0;i<3;i++){g.targets[i].hp=0;g.targets[i].state=EN_DEAD;}CK(dante_roundtrip_start(&g,entry));CK(g.anim==(entry==3?193:191));for(unsigned t=0;t<hz*2;t++){update(&g,B_SLASH,0,0,1.f/hz);CK(g.act==ROUNDTRIP&&g.phase==0&&!g.round_live);CK(g.anim_tick<=seq_counts[g.anim]-1);}update(&g,0,0,0,1.f/hz);CK(g.anim==192&&g.phase==1);for(unsigned t=0;t<hz/2;t++)update(&g,0,0,0,1.f/hz);CK(g.round_live&&g.event_done);CK(!dante_roundtrip_start(&g,3));}puts("PASS both Round Trip preparations, hold, release, no duplicate launch at 30/60/120 Hz");}
static void feet(void){for(unsigned t=0;t<80;t++){CK(rig_pose_fractional(215,t%seq_counts[215],1));P before=jp[8];for(unsigned side=0;side<2;side++){unsigned h=20+4*side;P a=jp[h+2],toe=jp[h+3];float toe_len=norm(sub(toe,a));CK(!rig_surface_foot(h,(P){0,0,0},(P){0,1,0},1));CK(rig_surface_foot(h,(P){0,20,0},unit((P){.2f,1,.15f}),.8f));CK(fabsf(norm(sub(jp[h+1],jp[h]))-norm(local[h+1]))<.01f);CK(fabsf(norm(sub(jp[h+2],jp[h+1]))-norm(local[h+2]))<.01f);CK(fabsf(norm(sub(jp[h+3],jp[h+2]))-toe_len)<.01f);for(unsigned j=h;j<h+4;j++)rotation(j);CK(!rig_surface_foot(h,(P){0,0,0},(P){1,0,0},1));CK(!rig_surface_foot(h,(P){0,NAN,0},(P){0,1,0},1));}CK(norm(sub(jp[8],before))==0);}puts("PASS synthetic sloped ground IK, limb lengths, rotation and unrelated hand isolation");}
int main(void){loadrig();catalog();transitions();roundtrip();feet();printf("PASS %u checks Part 2\n",checks);return 0;}
