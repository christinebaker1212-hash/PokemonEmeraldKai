#include "global.h"
#include "u3d.h"   // Moemon Kai: UNOVA's battles
extern char *getenv(const char *name);   // Moemon Kai: tests
#include "orre.h"   // Moemon Kai: ORRE's battles
#include "orre_shadow.h"   // Moemon Kai: Shadow Pokémon
bool8 MP_StadiumClause_Blocks(u8 battler, u8 moveEffect);   // Moemon Kai: mp_stadium_cup.c
bool8 MP_StadiumClause_SelfKo(void);
u16 MP_RegionVictorySong(u16 song);   // Moemon Kai (pokemon.c)
#include "battle_gen4.h"
#include "battle_gen59.h"
#include "battle_gimmick.h"
#include "mp_region.h"   // Moemon Kai: Gen 5-9
#include "mp.h"
#include "mp_dexplus.h"   // Moemon Co-op: the player's own POKéDEX
#include "mp_uistyle.h"
#include "mp/mp_join.h"
#include "battle.h"
#include "battle_message.h"
#include "battle_anim.h"
#include "battle_ai_script_commands.h"
#include "battle_scripts.h"
#include "constants/item_effects.h"
#include "item.h"
#include "util.h"
#include "pokemon.h"
#include "random.h"
#include "battle_controllers.h"
#include "battle_interface.h"
#include "text.h"
#include "sound.h"
#include "pokedex.h"
#include "recorded_battle.h"
#include "window.h"
#include "reshow_battle_screen.h"
#include "main.h"
#include "palette.h"
#include "money.h"
#include "bg.h"
#include "string_util.h"
#include "pokemon_icon.h"
#include "m4a.h"
#include "mail.h"
#include "event_data.h"
#include "pokemon_storage_system.h"
#include "task.h"
#include "naming_screen.h"
#include "battle_setup.h"
#include "overworld.h"
#include "party_menu.h"
#include "battle_arena.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "field_specials.h"
#include "pokemon_summary_screen.h"
#include "pokenav.h"
#include "menu_specialized.h"
#include "data.h"
#include "constants/abilities.h"
#include "constants/battle_anim.h"
#include "constants/battle_move_effects.h"
#include "constants/battle_string_ids.h"
#include "constants/hold_effects.h"
#include "constants/items.h"
#include "constants/map_types.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"

extern const u8 *const gBattleScriptsForMoveEffects[];

// Moemon Kai: CORROSION poisons POISON and STEEL types
#define CORRODES (gEffectBattler != gBattlerAttacker && gBattleMons[gBattlerAttacker].ability == ABILITY_CORROSION)
#define DEFENDER_IS_PROTECTED ((gProtectStructs[gBattlerTarget].protected) && (gBattleMoves[gCurrentMove].flags & FLAG_PROTECT_AFFECTED) \
    && !(gBattleMons[gBattlerAttacker].ability == ABILITY_UNSEEN_FIST && (gBattleMoves[gCurrentMove].flags & FLAG_MAKES_CONTACT)))   // Moemon Kai: UNSEEN FIST

#define LEVEL_UP_BANNER_START 416
#define LEVEL_UP_BANNER_END   512

#define TAG_LVLUP_BANNER_MON_ICON 55130

static bool8 IsTwoTurnsMove(u16 move);
static void TrySetDestinyBondToHappen(void);
static u8 AttacksThisTurn(u8 battler, u16 move); // Note: returns 1 if it's a charging turn, otherwise 2.
static void CheckWonderGuardAndLevitate(void);
static u8 ChangeStatBuffs(s8 statValue, u8 statId, u8, const u8 *BS_ptr);
static bool32 IsMonGettingExpSentOut(void);
static void InitLevelUpBanner(void);
static bool8 SlideInLevelUpBanner(void);
static bool8 SlideOutLevelUpBanner(void);
static void DrawLevelUpWindow1(void);
static void DrawLevelUpWindow2(void);
static void PutMonIconOnLvlUpBanner(void);
static void DrawLevelUpBannerText(void);
static void SpriteCB_MonIconOnLvlUpBanner(struct Sprite *sprite);

extern bool8 gMpTestGodMode;   // Moemon Kai: tests (src/mp_debug.c)
static void Cmd_attackcanceler(void);
static void Cmd_accuracycheck(void);
static void Cmd_attackstring(void);
static void Cmd_ppreduce(void);
static void Cmd_critcalc(void);
static void Cmd_damagecalc(void);
static void Cmd_typecalc(void);
static void Cmd_adjustnormaldamage(void);
static void Cmd_adjustnormaldamage2(void);
static void Cmd_attackanimation(void);
static void Cmd_waitanimation(void);
static void Cmd_healthbarupdate(void);
static void Cmd_datahpupdate(void);
static void Cmd_critmessage(void);
static void Cmd_effectivenesssound(void);
static void Cmd_resultmessage(void);
static void Cmd_printstring(void);
static void Cmd_printselectionstring(void);
static void Cmd_waitmessage(void);
static void Cmd_printfromtable(void);
static void Cmd_printselectionstringfromtable(void);
static void Cmd_seteffectwithchance(void);
static void Cmd_seteffectprimary(void);
static void Cmd_seteffectsecondary(void);
static void Cmd_clearstatusfromeffect(void);
static void Cmd_tryfaintmon(void);
static void Cmd_dofaintanimation(void);
static void Cmd_cleareffectsonfaint(void);
static void Cmd_jumpifstatus(void);
static void Cmd_jumpifstatus2(void);
static void Cmd_jumpifability(void);
static void Cmd_jumpifsideaffecting(void);
static void Cmd_jumpifstat(void);
static void Cmd_jumpifstatus3condition(void);
static void Cmd_jumpiftype(void);
static void Cmd_getexp(void);
static void Cmd_checkteamslost(void);
static void Cmd_movevaluescleanup(void);
static void Cmd_setmultihit(void);
static void Cmd_decrementmultihit(void);
static void Cmd_goto(void);
static void Cmd_jumpifbyte(void);
static void Cmd_jumpifhalfword(void);
static void Cmd_jumpifword(void);
static void Cmd_jumpifarrayequal(void);
static void Cmd_jumpifarraynotequal(void);
static void Cmd_setbyte(void);
static void Cmd_addbyte(void);
static void Cmd_subbyte(void);
static void Cmd_copyarray(void);
static void Cmd_copyarraywithindex(void);
static void Cmd_orbyte(void);
static void Cmd_orhalfword(void);
static void Cmd_orword(void);
static void Cmd_bicbyte(void);
static void Cmd_bichalfword(void);
static void Cmd_bicword(void);
static void Cmd_pause(void);
static void Cmd_waitstate(void);
static void Cmd_healthbar_update(void);
static void Cmd_return(void);
static void Cmd_end(void);
static void Cmd_end2(void);
static void Cmd_end3(void);
static void Cmd_jumpifaffectedbyprotect(void);
static void Cmd_call(void);
static void Cmd_jumpiftype2(void);
static void Cmd_jumpifabilitypresent(void);
static void Cmd_endselectionscript(void);
static void Cmd_playanimation(void);
static void Cmd_playanimation_var(void);
static void Cmd_setgraphicalstatchangevalues(void);
static void Cmd_playstatchangeanimation(void);
static void Cmd_moveend(void);
static void Cmd_typecalc2(void);
static void Cmd_returnatktoball(void);
static void Cmd_getswitchedmondata(void);
static void Cmd_switchindataupdate(void);
static void Cmd_switchinanim(void);
static void Cmd_jumpifcantswitch(void);
static void Cmd_openpartyscreen(void);
static void Cmd_switchhandleorder(void);
static void Cmd_switchineffects(void);
static void Cmd_trainerslidein(void);
static void Cmd_playse(void);
static void Cmd_fanfare(void);
static void Cmd_playfaintcry(void);
static void Cmd_endlinkbattle(void);
static void Cmd_returntoball(void);
static void Cmd_handlelearnnewmove(void);
static void Cmd_yesnoboxlearnmove(void);
static void Cmd_yesnoboxstoplearningmove(void);
static void Cmd_hitanimation(void);
static void Cmd_getmoneyreward(void);
static void Cmd_updatebattlermoves(void);
static void Cmd_swapattackerwithtarget(void);
static void Cmd_incrementgamestat(void);
static void Cmd_drawpartystatussummary(void);
static void Cmd_hidepartystatussummary(void);
static void Cmd_jumptocalledmove(void);
static void Cmd_statusanimation(void);
static void Cmd_status2animation(void);
static void Cmd_chosenstatusanimation(void);
static void Cmd_yesnobox(void);
static void Cmd_cancelallactions(void);
static void Cmd_adjustsetdamage(void);
static void Cmd_removeitem(void);
static void Cmd_atknameinbuff1(void);
static void Cmd_drawlvlupbox(void);
static void Cmd_resetsentmonsvalue(void);
static void Cmd_setatktoplayer0(void);
static void Cmd_makevisible(void);
static void Cmd_recordlastability(void);
static void Cmd_buffermovetolearn(void);
static void Cmd_jumpifplayerran(void);
static void Cmd_hpthresholds(void);
static void Cmd_hpthresholds2(void);
static void Cmd_useitemonopponent(void);
static void Cmd_various(void);
static void Cmd_setprotectlike(void);
static void Cmd_tryexplosion(void);
static void Cmd_setatkhptozero(void);
static void Cmd_jumpifnexttargetvalid(void);
static void Cmd_tryhealhalfhealth(void);
static void Cmd_trymirrormove(void);
static void Cmd_setrain(void);
static void Cmd_setreflect(void);
static void Cmd_setseeded(void);
static void Cmd_manipulatedamage(void);
static void Cmd_trysetrest(void);
static void Cmd_jumpifnotfirstturn(void);
static void Cmd_nop(void);
static void Cmd_jumpifcantmakeasleep(void);
static void Cmd_stockpile(void);
static void Cmd_stockpiletobasedamage(void);
static void Cmd_stockpiletohpheal(void);
static void Cmd_negativedamage(void);
static void Cmd_statbuffchange(void);
static void Cmd_normalisebuffs(void);
static void Cmd_setbide(void);
static void Cmd_confuseifrepeatingattackends(void);
static void Cmd_setmultihitcounter(void);
static void Cmd_initmultihitstring(void);
static void Cmd_forcerandomswitch(void);
static void Cmd_tryconversiontypechange(void);
static void Cmd_givepaydaymoney(void);
static void Cmd_setlightscreen(void);
static void Cmd_tryKO(void);
static void Cmd_damagetohalftargethp(void);
static void Cmd_setsandstorm(void);
static void Cmd_weatherdamage(void);
static void Cmd_tryinfatuating(void);
static void Cmd_updatestatusicon(void);
static void Cmd_setmist(void);
static void Cmd_setfocusenergy(void);
static void Cmd_transformdataexecution(void);
static void Cmd_setsubstitute(void);
static void Cmd_mimicattackcopy(void);
static void Cmd_metronome(void);
static void Cmd_dmgtolevel(void);
static void Cmd_psywavedamageeffect(void);
static void Cmd_counterdamagecalculator(void);
static void Cmd_mirrorcoatdamagecalculator(void);
static void Cmd_disablelastusedattack(void);
static void Cmd_trysetencore(void);
static void Cmd_painsplitdmgcalc(void);
static void Cmd_settypetorandomresistance(void);
static void Cmd_setalwayshitflag(void);
static void Cmd_copymovepermanently(void);
static void Cmd_trychoosesleeptalkmove(void);
static void Cmd_setdestinybond(void);
static void Cmd_trysetdestinybondtohappen(void);
static void Cmd_remaininghptopower(void);
static void Cmd_tryspiteppreduce(void);
static void Cmd_healpartystatus(void);
static void Cmd_cursetarget(void);
static void Cmd_trysetspikes(void);
static void Cmd_setforesight(void);
static void Cmd_trysetperishsong(void);
static void Cmd_rolloutdamagecalculation(void);
static void Cmd_jumpifconfusedandstatmaxed(void);
static void Cmd_furycuttercalc(void);
static void Cmd_friendshiptodamagecalculation(void);
static void Cmd_presentdamagecalculation(void);
static void Cmd_setsafeguard(void);
static void Cmd_magnitudedamagecalculation(void);
static void Cmd_jumpifnopursuitswitchdmg(void);
static void Cmd_setsunny(void);
static void Cmd_maxattackhalvehp(void);
static void Cmd_copyfoestats(void);
static void Cmd_rapidspinfree(void);
static void Cmd_setdefensecurlbit(void);
static void Cmd_recoverbasedonsunlight(void);
static void Cmd_hiddenpowercalc(void);
static void Cmd_selectfirstvalidtarget(void);
static void Cmd_trysetfutureattack(void);
static void Cmd_trydobeatup(void);
static void Cmd_setsemiinvulnerablebit(void);
static void Cmd_clearsemiinvulnerablebit(void);
static void Cmd_setminimize(void);
static void Cmd_sethail(void);
static void Cmd_trymemento(void);
static void Cmd_setforcedtarget(void);
static void Cmd_setcharge(void);
static void Cmd_callenvironmentattack(void);
static void Cmd_cureifburnedparalyzedorpoisoned(void);
static void Cmd_settorment(void);
static void Cmd_jumpifnodamage(void);
static void Cmd_settaunt(void);
static void Cmd_trysethelpinghand(void);
static void Cmd_tryswapitems(void);
static void Cmd_trycopyability(void);
static void Cmd_trywish(void);
static void Cmd_trysetroots(void);
static void Cmd_doubledamagedealtifdamaged(void);
static void Cmd_setyawn(void);
static void Cmd_setdamagetohealthdifference(void);
static void Cmd_scaledamagebyhealthratio(void);
static void Cmd_tryswapabilities(void);
static void Cmd_tryimprison(void);
static void Cmd_trysetgrudge(void);
static void Cmd_weightdamagecalculation(void);
static void Cmd_assistattackselect(void);
static void Cmd_trysetmagiccoat(void);
static void Cmd_trysetsnatch(void);
static void Cmd_trygetintimidatetarget(void);
static void Cmd_switchoutabilities(void);
static void Cmd_jumpifhasnohp(void);
static void Cmd_getsecretpowereffect(void);
static void Cmd_pickup(void);
static void Cmd_docastformchangeanimation(void);
static void Cmd_trycastformdatachange(void);
static void Cmd_settypebasedhalvers(void);
static void Cmd_setweatherballtype(void);
static void Cmd_tryrecycleitem(void);
static void Cmd_settypetoenvironment(void);
static void Cmd_pursuitdoubles(void);
static void Cmd_snatchsetbattlers(void);
static void Cmd_removelightscreenreflect(void);
static void Cmd_handleballthrow(void);
static void Cmd_givecaughtmon(void);
static u8 sMpCatchBattler;
static void Cmd_trysetcaughtmondexflags(void);
static void Cmd_displaydexinfo(void);
static void Cmd_trygivecaughtmonnick(void);
static void Cmd_subattackerhpbydmg(void);
static void Cmd_removeattackerstatus1(void);
static void Cmd_finishaction(void);
static void Cmd_finishturn(void);
static void Cmd_trainerslideout(void);
static void Cmd_mpstatgroup(void);
static void Cmd_mpcoopresolve(void);
static void Cmd_mpweathergroup(void);
static void Cmd_mpweathermsg(void);
static void Cmd_mpjoin(void);
static void Cmd_gen4(void);

void (*const gBattleScriptingCommandsTable[])(void) =
{
    [B_SCR_OP_ATTACKCANCELER]                  = Cmd_attackcanceler,                          //0x0
    [B_SCR_OP_ACCURACYCHECK]                   = Cmd_accuracycheck,                           //0x1
    [B_SCR_OP_ATTACKSTRING]                    = Cmd_attackstring,                            //0x2
    [B_SCR_OP_PPREDUCE]                        = Cmd_ppreduce,                                //0x3
    [B_SCR_OP_CRITCALC]                        = Cmd_critcalc,                                //0x4
    [B_SCR_OP_DAMAGECALC]                      = Cmd_damagecalc,                              //0x5
    [B_SCR_OP_TYPECALC]                        = Cmd_typecalc,                                //0x6
    [B_SCR_OP_ADJUSTNORMALDAMAGE]              = Cmd_adjustnormaldamage,                      //0x7
    [B_SCR_OP_ADJUSTNORMALDAMAGE2]             = Cmd_adjustnormaldamage2,                     //0x8
    [B_SCR_OP_ATTACKANIMATION]                 = Cmd_attackanimation,                         //0x9
    [B_SCR_OP_WAITANIMATION]                   = Cmd_waitanimation,                           //0xA
    [B_SCR_OP_HEALTHBARUPDATE]                 = Cmd_healthbarupdate,                         //0xB
    [B_SCR_OP_DATAHPUPDATE]                    = Cmd_datahpupdate,                            //0xC
    [B_SCR_OP_CRITMESSAGE]                     = Cmd_critmessage,                             //0xD
    [B_SCR_OP_EFFECTIVENESSSOUND]              = Cmd_effectivenesssound,                      //0xE
    [B_SCR_OP_RESULTMESSAGE]                   = Cmd_resultmessage,                           //0xF
    [B_SCR_OP_PRINTSTRING]                     = Cmd_printstring,                             //0x10
    [B_SCR_OP_PRINTSELECTIONSTRING]            = Cmd_printselectionstring,                    //0x11
    [B_SCR_OP_WAITMESSAGE]                     = Cmd_waitmessage,                             //0x12
    [B_SCR_OP_PRINTFROMTABLE]                  = Cmd_printfromtable,                          //0x13
    [B_SCR_OP_PRINTSELECTIONSTRINGFROMTABLE]   = Cmd_printselectionstringfromtable,           //0x14
    [B_SCR_OP_SETEFFECTWITHCHANCE]             = Cmd_seteffectwithchance,                     //0x15
    [B_SCR_OP_SETEFFECTPRIMARY]                = Cmd_seteffectprimary,                        //0x16
    [B_SCR_OP_SETEFFECTSECONDARY]              = Cmd_seteffectsecondary,                      //0x17
    [B_SCR_OP_CLEARSTATUSFROMEFFECT]           = Cmd_clearstatusfromeffect,                   //0x18
    [B_SCR_OP_TRYFAINTMON]                     = Cmd_tryfaintmon,                             //0x19
    [B_SCR_OP_DOFAINTANIMATION]                = Cmd_dofaintanimation,                        //0x1A
    [B_SCR_OP_CLEAREFFECTSONFAINT]             = Cmd_cleareffectsonfaint,                     //0x1B
    [B_SCR_OP_JUMPIFSTATUS]                    = Cmd_jumpifstatus,                            //0x1C
    [B_SCR_OP_JUMPIFSTATUS2]                   = Cmd_jumpifstatus2,                           //0x1D
    [B_SCR_OP_JUMPIFABILITY]                   = Cmd_jumpifability,                           //0x1E
    [B_SCR_OP_JUMPIFSIDEAFFECTING]             = Cmd_jumpifsideaffecting,                     //0x1F
    [B_SCR_OP_JUMPIFSTAT]                      = Cmd_jumpifstat,                              //0x20
    [B_SCR_OP_JUMPIFSTATUS3CONDITION]          = Cmd_jumpifstatus3condition,                  //0x21
    [B_SCR_OP_JUMPIFTYPE]                      = Cmd_jumpiftype,                              //0x22
    [B_SCR_OP_GETEXP]                          = Cmd_getexp,                                  //0x23
    [B_SCR_OP_CHECKTEAMSLOST]                  = Cmd_checkteamslost,                          //0x24
    [B_SCR_OP_MOVEVALUESCLEANUP]               = Cmd_movevaluescleanup,                       //0x25
    [B_SCR_OP_SETMULTIHIT]                     = Cmd_setmultihit,                             //0x26
    [B_SCR_OP_DECREMENTMULTIHIT]               = Cmd_decrementmultihit,                       //0x27
    [B_SCR_OP_GOTO]                            = Cmd_goto,                                    //0x28
    [B_SCR_OP_JUMPIFBYTE]                      = Cmd_jumpifbyte,                              //0x29
    [B_SCR_OP_JUMPIFHALFWORD]                  = Cmd_jumpifhalfword,                          //0x2A
    [B_SCR_OP_JUMPIFWORD]                      = Cmd_jumpifword,                              //0x2B
    [B_SCR_OP_JUMPIFARRAYEQUAL]                = Cmd_jumpifarrayequal,                        //0x2C
    [B_SCR_OP_JUMPIFARRAYNOTEQUAL]             = Cmd_jumpifarraynotequal,                     //0x2D
    [B_SCR_OP_SETBYTE]                         = Cmd_setbyte,                                 //0x2E
    [B_SCR_OP_ADDBYTE]                         = Cmd_addbyte,                                 //0x2F
    [B_SCR_OP_SUBBYTE]                         = Cmd_subbyte,                                 //0x30
    [B_SCR_OP_COPYARRAY]                       = Cmd_copyarray,                               //0x31
    [B_SCR_OP_COPYARRAYWITHINDEX]              = Cmd_copyarraywithindex,                      //0x32
    [B_SCR_OP_ORBYTE]                          = Cmd_orbyte,                                  //0x33
    [B_SCR_OP_ORHALFWORD]                      = Cmd_orhalfword,                              //0x34
    [B_SCR_OP_ORWORD]                          = Cmd_orword,                                  //0x35
    [B_SCR_OP_BICBYTE]                         = Cmd_bicbyte,                                 //0x36
    [B_SCR_OP_BICHALFWORD]                     = Cmd_bichalfword,                             //0x37
    [B_SCR_OP_BICWORD]                         = Cmd_bicword,                                 //0x38
    [B_SCR_OP_PAUSE]                           = Cmd_pause,                                   //0x39
    [B_SCR_OP_WAITSTATE]                       = Cmd_waitstate,                               //0x3A
    [B_SCR_OP_HEALTHBAR_UPDATE]                = Cmd_healthbar_update,                        //0x3B
    [B_SCR_OP_RETURN]                          = Cmd_return,                                  //0x3C
    [B_SCR_OP_END]                             = Cmd_end,                                     //0x3D
    [B_SCR_OP_END2]                            = Cmd_end2,                                    //0x3E
    [B_SCR_OP_END3]                            = Cmd_end3,                                    //0x3F
    [B_SCR_OP_JUMPIFAFFECTEDBYPROTECT]         = Cmd_jumpifaffectedbyprotect,                 //0x40
    [B_SCR_OP_CALL]                            = Cmd_call,                                    //0x41
    [B_SCR_OP_JUMPIFTYPE2]                     = Cmd_jumpiftype2,                             //0x42
    [B_SCR_OP_JUMPIFABILITYPRESENT]            = Cmd_jumpifabilitypresent,                    //0x43
    [B_SCR_OP_ENDSELECTIONSCRIPT]              = Cmd_endselectionscript,                      //0x44
    [B_SCR_OP_PLAYANIMATION]                   = Cmd_playanimation,                           //0x45
    [B_SCR_OP_PLAYANIMATION_VAR]               = Cmd_playanimation_var,                       //0x46
    [B_SCR_OP_SETGRAPHICALSTATCHANGEVALUES]    = Cmd_setgraphicalstatchangevalues,            //0x47
    [B_SCR_OP_PLAYSTATCHANGEANIMATION]         = Cmd_playstatchangeanimation,                 //0x48
    [B_SCR_OP_MOVEEND]                         = Cmd_moveend,                                 //0x49
    [B_SCR_OP_TYPECALC2]                       = Cmd_typecalc2,                               //0x4A
    [B_SCR_OP_RETURNATKTOBALL]                 = Cmd_returnatktoball,                         //0x4B
    [B_SCR_OP_GETSWITCHEDMONDATA]              = Cmd_getswitchedmondata,                      //0x4C
    [B_SCR_OP_SWITCHINDATAUPDATE]              = Cmd_switchindataupdate,                      //0x4D
    [B_SCR_OP_SWITCHINANIM]                    = Cmd_switchinanim,                            //0x4E
    [B_SCR_OP_JUMPIFCANTSWITCH]                = Cmd_jumpifcantswitch,                        //0x4F
    [B_SCR_OP_OPENPARTYSCREEN]                 = Cmd_openpartyscreen,                         //0x50
    [B_SCR_OP_SWITCHHANDLEORDER]               = Cmd_switchhandleorder,                       //0x51
    [B_SCR_OP_SWITCHINEFFECTS]                 = Cmd_switchineffects,                         //0x52
    [B_SCR_OP_TRAINERSLIDEIN]                  = Cmd_trainerslidein,                          //0x53
    [B_SCR_OP_PLAYSE]                          = Cmd_playse,                                  //0x54
    [B_SCR_OP_FANFARE]                         = Cmd_fanfare,                                 //0x55
    [B_SCR_OP_PLAYFAINTCRY]                    = Cmd_playfaintcry,                            //0x56
    [B_SCR_OP_ENDLINKBATTLE]                   = Cmd_endlinkbattle,                           //0x57
    [B_SCR_OP_RETURNTOBALL]                    = Cmd_returntoball,                            //0x58
    [B_SCR_OP_HANDLELEARNNEWMOVE]              = Cmd_handlelearnnewmove,                      //0x59
    [B_SCR_OP_YESNOBOXLEARNMOVE]               = Cmd_yesnoboxlearnmove,                       //0x5A
    [B_SCR_OP_YESNOBOXSTOPLEARNINGMOVE]        = Cmd_yesnoboxstoplearningmove,                //0x5B
    [B_SCR_OP_HITANIMATION]                    = Cmd_hitanimation,                            //0x5C
    [B_SCR_OP_GETMONEYREWARD]                  = Cmd_getmoneyreward,                          //0x5D
    [B_SCR_OP_UPDATEBATTLERMOVES]              = Cmd_updatebattlermoves,                      //0x5E
    [B_SCR_OP_SWAPATTACKERWITHTARGET]          = Cmd_swapattackerwithtarget,                  //0x5F
    [B_SCR_OP_INCREMENTGAMESTAT]               = Cmd_incrementgamestat,                       //0x60
    [B_SCR_OP_DRAWPARTYSTATUSSUMMARY]          = Cmd_drawpartystatussummary,                  //0x61
    [B_SCR_OP_HIDEPARTYSTATUSSUMMARY]          = Cmd_hidepartystatussummary,                  //0x62
    [B_SCR_OP_JUMPTOCALLEDMOVE]                = Cmd_jumptocalledmove,                        //0x63
    [B_SCR_OP_STATUSANIMATION]                 = Cmd_statusanimation,                         //0x64
    [B_SCR_OP_STATUS2ANIMATION]                = Cmd_status2animation,                        //0x65
    [B_SCR_OP_CHOSENSTATUSANIMATION]           = Cmd_chosenstatusanimation,                   //0x66
    [B_SCR_OP_YESNOBOX]                        = Cmd_yesnobox,                                //0x67
    [B_SCR_OP_CANCELALLACTIONS]                = Cmd_cancelallactions,                        //0x68
    [B_SCR_OP_ADJUSTSETDAMAGE]                 = Cmd_adjustsetdamage,                         //0x69
    [B_SCR_OP_REMOVEITEM]                      = Cmd_removeitem,                              //0x6A
    [B_SCR_OP_ATKNAMEINBUFF1]                  = Cmd_atknameinbuff1,                          //0x6B
    [B_SCR_OP_DRAWLVLUPBOX]                    = Cmd_drawlvlupbox,                            //0x6C
    [B_SCR_OP_RESETSENTMONSVALUE]              = Cmd_resetsentmonsvalue,                      //0x6D
    [B_SCR_OP_SETATKTOPLAYER0]                 = Cmd_setatktoplayer0,                         //0x6E
    [B_SCR_OP_MAKEVISIBLE]                     = Cmd_makevisible,                             //0x6F
    [B_SCR_OP_RECORDLASTABILITY]               = Cmd_recordlastability,                       //0x70
    [B_SCR_OP_BUFFERMOVETOLEARN]               = Cmd_buffermovetolearn,                       //0x71
    [B_SCR_OP_JUMPIFPLAYERRAN]                 = Cmd_jumpifplayerran,                         //0x72
    [B_SCR_OP_HPTHRESHOLDS]                    = Cmd_hpthresholds,                            //0x73
    [B_SCR_OP_HPTHRESHOLDS2]                   = Cmd_hpthresholds2,                           //0x74
    [B_SCR_OP_USEITEMONOPPONENT]               = Cmd_useitemonopponent,                       //0x75
    [B_SCR_OP_VARIOUS]                         = Cmd_various,                                 //0x76
    [B_SCR_OP_SETPROTECTLIKE]                  = Cmd_setprotectlike,                          //0x77
    [B_SCR_OP_TRYEXPLOSION]                    = Cmd_tryexplosion,                            //0x78
    [B_SCR_OP_SETATKHPTOZERO]                  = Cmd_setatkhptozero,                          //0x79
    [B_SCR_OP_JUMPIFNEXTTARGETVALID]           = Cmd_jumpifnexttargetvalid,                   //0x7A
    [B_SCR_OP_TRYHEALHALFHEALTH]               = Cmd_tryhealhalfhealth,                       //0x7B
    [B_SCR_OP_TRYMIRRORMOVE]                   = Cmd_trymirrormove,                           //0x7C
    [B_SCR_OP_SETRAIN]                         = Cmd_setrain,                                 //0x7D
    [B_SCR_OP_SETREFLECT]                      = Cmd_setreflect,                              //0x7E
    [B_SCR_OP_SETSEEDED]                       = Cmd_setseeded,                               //0x7F
    [B_SCR_OP_MANIPULATEDAMAGE]                = Cmd_manipulatedamage,                        //0x80
    [B_SCR_OP_TRYSETREST]                      = Cmd_trysetrest,                              //0x81
    [B_SCR_OP_JUMPIFNOTFIRSTTURN]              = Cmd_jumpifnotfirstturn,                      //0x82
    [B_SCR_OP_NOP]                             = Cmd_nop,                                     //0x83
    [B_SCR_OP_JUMPIFCANTMAKEASLEEP]            = Cmd_jumpifcantmakeasleep,                    //0x84
    [B_SCR_OP_STOCKPILE]                       = Cmd_stockpile,                               //0x85
    [B_SCR_OP_STOCKPILETOBASEDAMAGE]           = Cmd_stockpiletobasedamage,                   //0x86
    [B_SCR_OP_STOCKPILETOHPHEAL]               = Cmd_stockpiletohpheal,                       //0x87
    [B_SCR_OP_NEGATIVEDAMAGE]                  = Cmd_negativedamage,                          //0x88
    [B_SCR_OP_STATBUFFCHANGE]                  = Cmd_statbuffchange,                          //0x89
    [B_SCR_OP_NORMALISEBUFFS]                  = Cmd_normalisebuffs,                          //0x8A
    [B_SCR_OP_SETBIDE]                         = Cmd_setbide,                                 //0x8B
    [B_SCR_OP_CONFUSEIFREPEATINGATTACKENDS]    = Cmd_confuseifrepeatingattackends,            //0x8C
    [B_SCR_OP_SETMULTIHITCOUNTER]              = Cmd_setmultihitcounter,                      //0x8D
    [B_SCR_OP_INITMULTIHITSTRING]              = Cmd_initmultihitstring,                      //0x8E
    [B_SCR_OP_FORCERANDOMSWITCH]               = Cmd_forcerandomswitch,                       //0x8F
    [B_SCR_OP_TRYCONVERSIONTYPECHANGE]         = Cmd_tryconversiontypechange,                 //0x90
    [B_SCR_OP_GIVEPAYDAYMONEY]                 = Cmd_givepaydaymoney,                         //0x91
    [B_SCR_OP_SETLIGHTSCREEN]                  = Cmd_setlightscreen,                          //0x92
    [B_SCR_OP_TRYKO]                           = Cmd_tryKO,                                   //0x93
    [B_SCR_OP_DAMAGETOHALFTARGETHP]            = Cmd_damagetohalftargethp,                    //0x94
    [B_SCR_OP_SETSANDSTORM]                    = Cmd_setsandstorm,                            //0x95
    [B_SCR_OP_WEATHERDAMAGE]                   = Cmd_weatherdamage,                           //0x96
    [B_SCR_OP_TRYINFATUATING]                  = Cmd_tryinfatuating,                          //0x97
    [B_SCR_OP_UPDATESTATUSICON]                = Cmd_updatestatusicon,                        //0x98
    [B_SCR_OP_SETMIST]                         = Cmd_setmist,                                 //0x99
    [B_SCR_OP_SETFOCUSENERGY]                  = Cmd_setfocusenergy,                          //0x9A
    [B_SCR_OP_TRANSFORMDATAEXECUTION]          = Cmd_transformdataexecution,                  //0x9B
    [B_SCR_OP_SETSUBSTITUTE]                   = Cmd_setsubstitute,                           //0x9C
    [B_SCR_OP_MIMICATTACKCOPY]                 = Cmd_mimicattackcopy,                         //0x9D
    [B_SCR_OP_METRONOME]                       = Cmd_metronome,                               //0x9E
    [B_SCR_OP_DMGTOLEVEL]                      = Cmd_dmgtolevel,                              //0x9F
    [B_SCR_OP_PSYWAVEDAMAGEEFFECT]             = Cmd_psywavedamageeffect,                     //0xA0
    [B_SCR_OP_COUNTERDAMAGECALCULATOR]         = Cmd_counterdamagecalculator,                 //0xA1
    [B_SCR_OP_MIRRORCOATDAMAGECALCULATOR]      = Cmd_mirrorcoatdamagecalculator,              //0xA2
    [B_SCR_OP_DISABLELASTUSEDATTACK]           = Cmd_disablelastusedattack,                   //0xA3
    [B_SCR_OP_TRYSETENCORE]                    = Cmd_trysetencore,                            //0xA4
    [B_SCR_OP_PAINSPLITDMGCALC]                = Cmd_painsplitdmgcalc,                        //0xA5
    [B_SCR_OP_SETTYPETORANDOMRESISTANCE]       = Cmd_settypetorandomresistance,               //0xA6
    [B_SCR_OP_SETALWAYSHITFLAG]                = Cmd_setalwayshitflag,                        //0xA7
    [B_SCR_OP_COPYMOVEPERMANENTLY]             = Cmd_copymovepermanently,                     //0xA8
    [B_SCR_OP_TRYCHOOSESLEEPTALKMOVE]          = Cmd_trychoosesleeptalkmove,                  //0xA9
    [B_SCR_OP_SETDESTINYBOND]                  = Cmd_setdestinybond,                          //0xAA
    [B_SCR_OP_TRYSETDESTINYBONDTOHAPPEN]       = Cmd_trysetdestinybondtohappen,               //0xAB
    [B_SCR_OP_REMAININGHPTOPOWER]              = Cmd_remaininghptopower,                      //0xAC
    [B_SCR_OP_TRYSPITEPPREDUCE]                = Cmd_tryspiteppreduce,                        //0xAD
    [B_SCR_OP_HEALPARTYSTATUS]                 = Cmd_healpartystatus,                         //0xAE
    [B_SCR_OP_CURSETARGET]                     = Cmd_cursetarget,                             //0xAF
    [B_SCR_OP_TRYSETSPIKES]                    = Cmd_trysetspikes,                            //0xB0
    [B_SCR_OP_SETFORESIGHT]                    = Cmd_setforesight,                            //0xB1
    [B_SCR_OP_TRYSETPERISHSONG]                = Cmd_trysetperishsong,                        //0xB2
    [B_SCR_OP_ROLLOUTDAMAGECALCULATION]        = Cmd_rolloutdamagecalculation,                //0xB3
    [B_SCR_OP_JUMPIFCONFUSEDANDSTATMAXED]      = Cmd_jumpifconfusedandstatmaxed,              //0xB4
    [B_SCR_OP_FURYCUTTERCALC]                  = Cmd_furycuttercalc,                          //0xB5
    [B_SCR_OP_FRIENDSHIPTODAMAGECALCULATION]   = Cmd_friendshiptodamagecalculation,           //0xB6
    [B_SCR_OP_PRESENTDAMAGECALCULATION]        = Cmd_presentdamagecalculation,                //0xB7
    [B_SCR_OP_SETSAFEGUARD]                    = Cmd_setsafeguard,                            //0xB8
    [B_SCR_OP_MAGNITUDEDAMAGECALCULATION]      = Cmd_magnitudedamagecalculation,              //0xB9
    [B_SCR_OP_JUMPIFNOPURSUITSWITCHDMG]        = Cmd_jumpifnopursuitswitchdmg,                //0xBA
    [B_SCR_OP_SETSUNNY]                        = Cmd_setsunny,                                //0xBB
    [B_SCR_OP_MAXATTACKHALVEHP]                = Cmd_maxattackhalvehp,                        //0xBC
    [B_SCR_OP_COPYFOESTATS]                    = Cmd_copyfoestats,                            //0xBD
    [B_SCR_OP_RAPIDSPINFREE]                   = Cmd_rapidspinfree,                           //0xBE
    [B_SCR_OP_SETDEFENSECURLBIT]               = Cmd_setdefensecurlbit,                       //0xBF
    [B_SCR_OP_RECOVERBASEDONSUNLIGHT]          = Cmd_recoverbasedonsunlight,                  //0xC0
    [B_SCR_OP_HIDDENPOWERCALC]                 = Cmd_hiddenpowercalc,                         //0xC1
    [B_SCR_OP_SELECTFIRSTVALIDTARGET]          = Cmd_selectfirstvalidtarget,                  //0xC2
    [B_SCR_OP_TRYSETFUTUREATTACK]              = Cmd_trysetfutureattack,                      //0xC3
    [B_SCR_OP_TRYDOBEATUP]                     = Cmd_trydobeatup,                             //0xC4
    [B_SCR_OP_SETSEMIINVULNERABLEBIT]          = Cmd_setsemiinvulnerablebit,                  //0xC5
    [B_SCR_OP_CLEARSEMIINVULNERABLEBIT]        = Cmd_clearsemiinvulnerablebit,                //0xC6
    [B_SCR_OP_SETMINIMIZE]                     = Cmd_setminimize,                             //0xC7
    [B_SCR_OP_SETHAIL]                         = Cmd_sethail,                                 //0xC8
    [B_SCR_OP_TRYMEMENTO]                      = Cmd_trymemento,                              //0xC9
    [B_SCR_OP_SETFORCEDTARGET]                 = Cmd_setforcedtarget,                         //0xCA
    [B_SCR_OP_SETCHARGE]                       = Cmd_setcharge,                               //0xCB
    [B_SCR_OP_CALLENVIRONMENTATTACK]           = Cmd_callenvironmentattack,                   //0xCC
    [B_SCR_OP_CUREIFBURNEDPARALYZEDORPOISONED] = Cmd_cureifburnedparalyzedorpoisoned,         //0xCD
    [B_SCR_OP_SETTORMENT]                      = Cmd_settorment,                              //0xCE
    [B_SCR_OP_JUMPIFNODAMAGE]                  = Cmd_jumpifnodamage,                          //0xCF
    [B_SCR_OP_SETTAUNT]                        = Cmd_settaunt,                                //0xD0
    [B_SCR_OP_TRYSETHELPINGHAND]               = Cmd_trysethelpinghand,                       //0xD1
    [B_SCR_OP_TRYSWAPITEMS]                    = Cmd_tryswapitems,                            //0xD2
    [B_SCR_OP_TRYCOPYABILITY]                  = Cmd_trycopyability,                          //0xD3
    [B_SCR_OP_TRYWISH]                         = Cmd_trywish,                                 //0xD4
    [B_SCR_OP_TRYSETROOTS]                     = Cmd_trysetroots,                             //0xD5
    [B_SCR_OP_DOUBLEDAMAGEDEALTIFDAMAGED]      = Cmd_doubledamagedealtifdamaged,              //0xD6
    [B_SCR_OP_SETYAWN]                         = Cmd_setyawn,                                 //0xD7
    [B_SCR_OP_SETDAMAGETOHEALTHDIFFERENCE]     = Cmd_setdamagetohealthdifference,             //0xD8
    [B_SCR_OP_SCALEDAMAGEBYHEALTHRATIO]        = Cmd_scaledamagebyhealthratio,                //0xD9
    [B_SCR_OP_TRYSWAPABILITIES]                = Cmd_tryswapabilities,                        //0xDA
    [B_SCR_OP_TRYIMPRISON]                     = Cmd_tryimprison,                             //0xDB
    [B_SCR_OP_TRYSETGRUDGE]                    = Cmd_trysetgrudge,                            //0xDC
    [B_SCR_OP_WEIGHTDAMAGECALCULATION]         = Cmd_weightdamagecalculation,                 //0xDD
    [B_SCR_OP_ASSISTATTACKSELECT]              = Cmd_assistattackselect,                      //0xDE
    [B_SCR_OP_TRYSETMAGICCOAT]                 = Cmd_trysetmagiccoat,                         //0xDF
    [B_SCR_OP_TRYSETSNATCH]                    = Cmd_trysetsnatch,                            //0xE0
    [B_SCR_OP_TRYGETINTIMIDATETARGET]          = Cmd_trygetintimidatetarget,                  //0xE1
    [B_SCR_OP_SWITCHOUTABILITIES]              = Cmd_switchoutabilities,                      //0xE2
    [B_SCR_OP_JUMPIFHASNOHP]                   = Cmd_jumpifhasnohp,                           //0xE3
    [B_SCR_OP_GETSECRETPOWEREFFECT]            = Cmd_getsecretpowereffect,                    //0xE4
    [B_SCR_OP_PICKUP]                          = Cmd_pickup,                                  //0xE5
    [B_SCR_OP_DOCASTFORMCHANGEANIMATION]       = Cmd_docastformchangeanimation,               //0xE6
    [B_SCR_OP_TRYCASTFORMDATACHANGE]           = Cmd_trycastformdatachange,                   //0xE7
    [B_SCR_OP_SETTYPEBASEDHALVERS]             = Cmd_settypebasedhalvers,                     //0xE8
    [B_SCR_OP_SETWEATHERBALLTYPE]              = Cmd_setweatherballtype,                      //0xE9
    [B_SCR_OP_TRYRECYCLEITEM]                  = Cmd_tryrecycleitem,                          //0xEA
    [B_SCR_OP_SETTYPETOENVIRONMENT]            = Cmd_settypetoenvironment,                    //0xEB
    [B_SCR_OP_PURSUITDOUBLES]                  = Cmd_pursuitdoubles,                          //0xEC
    [B_SCR_OP_SNATCHSETBATTLERS]               = Cmd_snatchsetbattlers,                       //0xED
    [B_SCR_OP_REMOVELIGHTSCREENREFLECT]        = Cmd_removelightscreenreflect,                //0xEE
    [B_SCR_OP_HANDLEBALLTHROW]                 = Cmd_handleballthrow,                         //0xEF
    [B_SCR_OP_GIVECAUGHTMON]                   = Cmd_givecaughtmon,                           //0xF0
    [B_SCR_OP_TRYSETCAUGHTMONDEXFLAGS]         = Cmd_trysetcaughtmondexflags,                 //0xF1
    [B_SCR_OP_DISPLAYDEXINFO]                  = Cmd_displaydexinfo,                          //0xF2
    [B_SCR_OP_TRYGIVECAUGHTMONNICK]            = Cmd_trygivecaughtmonnick,                    //0xF3
    [B_SCR_OP_SUBATTACKERHPBYDMG]              = Cmd_subattackerhpbydmg,                      //0xF4
    [B_SCR_OP_REMOVEATTACKERSTATUS1]           = Cmd_removeattackerstatus1,                   //0xF5
    [B_SCR_OP_FINISHACTION]                    = Cmd_finishaction,                            //0xF6
    [B_SCR_OP_FINISHTURN]                      = Cmd_finishturn,                              //0xF7
    [B_SCR_OP_TRAINERSLIDEOUT]                 = Cmd_trainerslideout,                         //0xF8
    [B_SCR_OP_MPSTATGROUP]                     = Cmd_mpstatgroup,                             //0xF9
    [B_SCR_OP_MPCOOPRESOLVE]                   = Cmd_mpcoopresolve,                           //0xFA
    [B_SCR_OP_MPWEATHERGROUP]                  = Cmd_mpweathergroup,                          //0xFB
    [B_SCR_OP_MPWEATHERMSG]                    = Cmd_mpweathermsg,                            //0xFC
    [B_SCR_OP_MPJOIN]                          = Cmd_mpjoin,                                  //0xFD
    [B_SCR_OP_GEN4]                            = Cmd_gen4,                                    //0xFE
};

struct StatFractions
{
    u8 dividend;
    u8 divisor;
};

static const struct StatFractions sAccuracyStageRatios[] =
{
    { 33, 100}, // -6
    { 36, 100}, // -5
    { 43, 100}, // -4
    { 50, 100}, // -3
    { 60, 100}, // -2
    { 75, 100}, // -1
    {  1,   1}, //  0
    {133, 100}, // +1
    {166, 100}, // +2
    {  2,   1}, // +3
    {233, 100}, // +4
    {133,  50}, // +5
    {  3,   1}, // +6
};

// The chance is 1/N for each stage.
static const u16 sCriticalHitChance[] = {16, 8, 4, 3, 2};

static const u32 sStatusFlagsForMoveEffects[NUM_MOVE_EFFECTS] =
{
    [MOVE_EFFECT_SLEEP]          = STATUS1_SLEEP,
    [MOVE_EFFECT_POISON]         = STATUS1_POISON,
    [MOVE_EFFECT_BURN]           = STATUS1_BURN,
    [MOVE_EFFECT_FREEZE]         = STATUS1_FREEZE,
    [MOVE_EFFECT_PARALYSIS]      = STATUS1_PARALYSIS,
    [MOVE_EFFECT_TOXIC]          = STATUS1_TOXIC_POISON,
    [MOVE_EFFECT_CONFUSION]      = STATUS2_CONFUSION,
    [MOVE_EFFECT_FLINCH]         = STATUS2_FLINCHED,
    [MOVE_EFFECT_UPROAR]         = STATUS2_UPROAR,
    [MOVE_EFFECT_CHARGING]       = STATUS2_MULTIPLETURNS,
    [MOVE_EFFECT_WRAP]           = STATUS2_WRAPPED,
    [MOVE_EFFECT_RECHARGE]       = STATUS2_RECHARGE,
    [MOVE_EFFECT_PREVENT_ESCAPE] = STATUS2_ESCAPE_PREVENTION,
    [MOVE_EFFECT_NIGHTMARE]      = STATUS2_NIGHTMARE,
    [MOVE_EFFECT_THRASH]         = STATUS2_LOCK_CONFUSE,
};

static const u8 *const sMoveEffectBS_Ptrs[] =
{
    [0]                            = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_SLEEP]            = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_POISON]           = BattleScript_MoveEffectPoison,
    [MOVE_EFFECT_BURN]             = BattleScript_MoveEffectBurn,
    [MOVE_EFFECT_FREEZE]           = BattleScript_MoveEffectFreeze,
    [MOVE_EFFECT_PARALYSIS]        = BattleScript_MoveEffectParalysis,
    [MOVE_EFFECT_TOXIC]            = BattleScript_MoveEffectToxic,
    [MOVE_EFFECT_CONFUSION]        = BattleScript_MoveEffectConfusion,
    [MOVE_EFFECT_FLINCH]           = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_TRI_ATTACK]       = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_UPROAR]           = BattleScript_MoveEffectUproar,
    [MOVE_EFFECT_PAYDAY]           = BattleScript_MoveEffectPayDay,
    [MOVE_EFFECT_CHARGING]         = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_WRAP]             = BattleScript_MoveEffectWrap,
    [MOVE_EFFECT_RECOIL_25]        = BattleScript_MoveEffectRecoil,
    [MOVE_EFFECT_ATK_PLUS_1]       = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_DEF_PLUS_1]       = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_SPD_PLUS_1]       = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_SP_ATK_PLUS_1]    = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_SP_DEF_PLUS_1]    = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_ACC_PLUS_1]       = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_EVS_PLUS_1]       = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_ATK_MINUS_1]      = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_DEF_MINUS_1]      = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_SPD_MINUS_1]      = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_SP_ATK_MINUS_1]   = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_SP_DEF_MINUS_1]   = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_ACC_MINUS_1]      = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_EVS_MINUS_1]      = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_RECHARGE]         = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_RAGE]             = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_STEAL_ITEM]       = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_PREVENT_ESCAPE]   = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_NIGHTMARE]        = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_ALL_STATS_UP]     = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_RAPIDSPIN]        = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_REMOVE_PARALYSIS] = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_ATK_DEF_DOWN]     = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_RECOIL_33]        = BattleScript_MoveEffectRecoil,
    [MOVE_EFFECT_DEF_SPDEF_DOWN]   = BattleScript_MoveEffectSleep,
    [MOVE_EFFECT_RECOIL_50]        = BattleScript_MoveEffectRecoil,
};

static const struct WindowTemplate sUnusedWinTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 3,
    .width = 7,
    .height = 15,
    .paletteNum = 31,
    .baseBlock = 0x3F
};

static const u16 sLevelUpBanner_Pal[] = INCGFX_U16("graphics/battle_interface/level_up_banner.png", ".gbapal");
static const u32 sLevelUpBanner_Gfx[] = INCGFX_U32("graphics/battle_interface/level_up_banner.png", ".4bpp.lz");

// unused
static const u8 sRubyLevelUpStatBoxStats[] =
{
    MON_DATA_MAX_HP, MON_DATA_SPATK, MON_DATA_ATK,
    MON_DATA_SPDEF, MON_DATA_DEF, MON_DATA_SPEED
};

static const struct OamData sOamData_MonIconOnLvlUpBanner =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_MonIconOnLvlUpBanner =
{
    .tileTag = TAG_LVLUP_BANNER_MON_ICON,
    .paletteTag = TAG_LVLUP_BANNER_MON_ICON,
    .oam = &sOamData_MonIconOnLvlUpBanner,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MonIconOnLvlUpBanner
};

static const u16 sProtectSuccessRates[] = {USHRT_MAX, USHRT_MAX / 2, USHRT_MAX / 4, USHRT_MAX / 8};

#define MIMIC_FORBIDDEN_END             0xFFFE
#define METRONOME_FORBIDDEN_END         0xFFFF
#define ASSIST_FORBIDDEN_END            0xFFFF

static const u16 sMovesForbiddenToCopy[] =
{
    MOVE_METRONOME,
    MOVE_STRUGGLE,
    MOVE_SKETCH,
    MOVE_MIMIC,
    MIMIC_FORBIDDEN_END,
    MOVE_COUNTER,
    MOVE_MIRROR_COAT,
    MOVE_PROTECT,
    MOVE_DETECT,
    MOVE_ENDURE,
    MOVE_DESTINY_BOND,
    MOVE_SLEEP_TALK,
    MOVE_THIEF,
    MOVE_FOLLOW_ME,
    MOVE_SNATCH,
    MOVE_HELPING_HAND,
    MOVE_COVET,
    MOVE_TRICK,
    MOVE_FOCUS_PUNCH,
    MOVE_SHADOW_RUSH,   // Moemon Kai: Colosseum's: no METRONOME, MIMIC or SKETCH of it
    METRONOME_FORBIDDEN_END
};

static const u8 sFlailHpScaleToPowerTable[] =
{
    1, 200,
    4, 150,
    9, 100,
    16, 80,
    32, 40,
    48, 20
};

static const u16 sNaturePowerMoves[] =
{
    [BATTLE_ENVIRONMENT_GRASS]      = MOVE_STUN_SPORE,
    [BATTLE_ENVIRONMENT_LONG_GRASS] = MOVE_RAZOR_LEAF,
    [BATTLE_ENVIRONMENT_SAND]       = MOVE_EARTHQUAKE,
    [BATTLE_ENVIRONMENT_UNDERWATER] = MOVE_HYDRO_PUMP,
    [BATTLE_ENVIRONMENT_WATER]      = MOVE_SURF,
    [BATTLE_ENVIRONMENT_POND]       = MOVE_BUBBLE_BEAM,
    [BATTLE_ENVIRONMENT_MOUNTAIN]   = MOVE_ROCK_SLIDE,
    [BATTLE_ENVIRONMENT_CAVE]       = MOVE_SHADOW_BALL,
    [BATTLE_ENVIRONMENT_BUILDING]   = MOVE_SWIFT,
    [BATTLE_ENVIRONMENT_PLAIN]      = MOVE_SWIFT
};

// format: min. weight (hectograms), base power
static const u16 sWeightToDamageTable[] =
{
    100, 20,
    250, 40,
    500, 60,
    1000, 80,
    2000, 100,
    0xFFFF, 0xFFFF
};

static const u16 sPickupItems[] =
{
    ITEM_POTION,
    ITEM_ANTIDOTE,
    ITEM_SUPER_POTION,
    ITEM_GREAT_BALL,
    ITEM_REPEL,
    ITEM_ESCAPE_ROPE,
    ITEM_X_ATTACK,
    ITEM_FULL_HEAL,
    ITEM_ULTRA_BALL,
    ITEM_HYPER_POTION,
    ITEM_RARE_CANDY,
    ITEM_PROTEIN,
    ITEM_REVIVE,
    ITEM_HP_UP,
    ITEM_FULL_RESTORE,
    ITEM_MAX_REVIVE,
    ITEM_PP_UP,
    ITEM_MAX_ELIXIR,
};

static const u16 sRarePickupItems[] =
{
    ITEM_HYPER_POTION,
    ITEM_NUGGET,
    ITEM_KINGS_ROCK,
    ITEM_FULL_RESTORE,
    ITEM_ETHER,
    ITEM_WHITE_HERB,
    ITEM_TM_REST,
    ITEM_ELIXIR,
    ITEM_TM_FOCUS_PUNCH,
    ITEM_LEFTOVERS,
    ITEM_TM_EARTHQUAKE,
};

static const u8 sPickupProbabilities[] =
{
    30, 40, 50, 60, 70, 80, 90, 94, 98
};

static const u8 sEnvironmentToType[] =
{
    [BATTLE_ENVIRONMENT_GRASS]      = TYPE_GRASS,
    [BATTLE_ENVIRONMENT_LONG_GRASS] = TYPE_GRASS,
    [BATTLE_ENVIRONMENT_SAND]       = TYPE_GROUND,
    [BATTLE_ENVIRONMENT_UNDERWATER] = TYPE_WATER,
    [BATTLE_ENVIRONMENT_WATER]      = TYPE_WATER,
    [BATTLE_ENVIRONMENT_POND]       = TYPE_WATER,
    [BATTLE_ENVIRONMENT_MOUNTAIN]   = TYPE_ROCK,
    [BATTLE_ENVIRONMENT_CAVE]       = TYPE_ROCK,
    [BATTLE_ENVIRONMENT_BUILDING]   = TYPE_NORMAL,
    [BATTLE_ENVIRONMENT_PLAIN]      = TYPE_NORMAL,
};

// - ITEM_ULTRA_BALL skips Master Ball and ITEM_NONE
static const u8 sBallCatchBonuses[] =
{
    [ITEM_ULTRA_BALL - ITEM_ULTRA_BALL]  = 20,
    [ITEM_GREAT_BALL - ITEM_ULTRA_BALL]  = 15,
    [ITEM_POKE_BALL - ITEM_ULTRA_BALL]   = 10,
    [ITEM_SAFARI_BALL - ITEM_ULTRA_BALL] = 15
};

// In Battle Palace, moves are chosen based on the pokemons nature rather than by the player
// Moves are grouped into "Attack", "Defense", or "Support" (see PALACE_MOVE_GROUP_*)
// Each nature has a certain percent chance of selecting a move from a particular group
// and a separate percent chance for each group when at or below 50% HP
// The table below doesn't list percentages for Support because you can subtract the other two
// Support percentages are listed in comments off to the side instead
#define PALACE_STYLE(atk, def, atkLow, defLow) {atk, atk + def, atkLow, atkLow + defLow}

const ALIGNED(4) u8 gBattlePalaceNatureToMoveGroupLikelihood[NUM_NATURES][4] =
{
    [NATURE_HARDY]   = PALACE_STYLE(61,  7, 61,  7), // 32% support >= 50% HP, 32% support < 50% HP
    [NATURE_LONELY]  = PALACE_STYLE(20, 25, 84,  8), // 55%,  8%
    [NATURE_BRAVE]   = PALACE_STYLE(70, 15, 32, 60), // 15%,  8%
    [NATURE_ADAMANT] = PALACE_STYLE(38, 31, 70, 15), // 31%, 15%
    [NATURE_NAUGHTY] = PALACE_STYLE(20, 70, 70, 22), // 10%,  8%
    [NATURE_BOLD]    = PALACE_STYLE(30, 20, 32, 58), // 50%, 10%
    [NATURE_DOCILE]  = PALACE_STYLE(56, 22, 56, 22), // 22%, 22%
    [NATURE_RELAXED] = PALACE_STYLE(25, 15, 75, 15), // 60%, 10%
    [NATURE_IMPISH]  = PALACE_STYLE(69,  6, 28, 55), // 25%, 17%
    [NATURE_LAX]     = PALACE_STYLE(35, 10, 29,  6), // 55%, 65%
    [NATURE_TIMID]   = PALACE_STYLE(62, 10, 30, 20), // 28%, 50%
    [NATURE_HASTY]   = PALACE_STYLE(58, 37, 88,  6), //  5%,  6%
    [NATURE_SERIOUS] = PALACE_STYLE(34, 11, 29, 11), // 55%, 60%
    [NATURE_JOLLY]   = PALACE_STYLE(35,  5, 35, 60), // 60%,  5%
    [NATURE_NAIVE]   = PALACE_STYLE(56, 22, 56, 22), // 22%, 22%
    [NATURE_MODEST]  = PALACE_STYLE(35, 45, 34, 60), // 20%,  6%
    [NATURE_MILD]    = PALACE_STYLE(44, 50, 34,  6), //  6%, 60%
    [NATURE_QUIET]   = PALACE_STYLE(56, 22, 56, 22), // 22%, 22%
    [NATURE_BASHFUL] = PALACE_STYLE(30, 58, 30, 58), // 12%, 12%
    [NATURE_RASH]    = PALACE_STYLE(30, 13, 27,  6), // 57%, 67%
    [NATURE_CALM]    = PALACE_STYLE(40, 50, 25, 62), // 10%, 13%
    [NATURE_GENTLE]  = PALACE_STYLE(18, 70, 90,  5), // 12%,  5%
    [NATURE_SASSY]   = PALACE_STYLE(88,  6, 22, 20), //  6%, 58%
    [NATURE_CAREFUL] = PALACE_STYLE(42, 50, 42,  5), //  8%, 53%
    [NATURE_QUIRKY]  = PALACE_STYLE(56, 22, 56, 22)  // 22%, 22%
};

static const u8 sBattlePalaceNatureToFlavorTextId[NUM_NATURES] =
{
    [NATURE_HARDY]   = B_MSG_EAGER_FOR_MORE,
    [NATURE_LONELY]  = B_MSG_GLINT_IN_EYE,
    [NATURE_BRAVE]   = B_MSG_GETTING_IN_POS,
    [NATURE_ADAMANT] = B_MSG_GLINT_IN_EYE,
    [NATURE_NAUGHTY] = B_MSG_GLINT_IN_EYE,
    [NATURE_BOLD]    = B_MSG_GETTING_IN_POS,
    [NATURE_DOCILE]  = B_MSG_EAGER_FOR_MORE,
    [NATURE_RELAXED] = B_MSG_GLINT_IN_EYE,
    [NATURE_IMPISH]  = B_MSG_GETTING_IN_POS,
    [NATURE_LAX]     = B_MSG_GROWL_DEEPLY,
    [NATURE_TIMID]   = B_MSG_GROWL_DEEPLY,
    [NATURE_HASTY]   = B_MSG_GLINT_IN_EYE,
    [NATURE_SERIOUS] = B_MSG_EAGER_FOR_MORE,
    [NATURE_JOLLY]   = B_MSG_GETTING_IN_POS,
    [NATURE_NAIVE]   = B_MSG_EAGER_FOR_MORE,
    [NATURE_MODEST]  = B_MSG_GETTING_IN_POS,
    [NATURE_MILD]    = B_MSG_GROWL_DEEPLY,
    [NATURE_QUIET]   = B_MSG_EAGER_FOR_MORE,
    [NATURE_BASHFUL] = B_MSG_EAGER_FOR_MORE,
    [NATURE_RASH]    = B_MSG_GROWL_DEEPLY,
    [NATURE_CALM]    = B_MSG_GETTING_IN_POS,
    [NATURE_GENTLE]  = B_MSG_GLINT_IN_EYE,
    [NATURE_SASSY]   = B_MSG_GROWL_DEEPLY,
    [NATURE_CAREFUL] = B_MSG_GROWL_DEEPLY,
    [NATURE_QUIRKY]  = B_MSG_EAGER_FOR_MORE,
};

static void Cmd_attackcanceler(void)
{
    s32 i;

    if (gBattleOutcome != 0)
    {
        gCurrentActionFuncId = B_ACTION_FINISHED;
        return;
    }
    if (gBattleMons[gBattlerAttacker].hp == 0 && !(gHitMarker & HITMARKER_NO_ATTACKSTRING))
    {
        gHitMarker |= HITMARKER_UNABLE_TO_USE_MOVE;
        gBattlescriptCurrInstr = BattleScript_MoveEnd;
        return;
    }
    if (AtkCanceler_UnableToUseMove())
        return;
    if (AbilityBattleEffects(ABILITYEFFECT_MOVES_BLOCK, gBattlerTarget, 0, 0, 0))
        return;
    if (!gBattleMons[gBattlerAttacker].pp[gCurrMovePos] && gCurrentMove != MOVE_STRUGGLE && !(gHitMarker & (HITMARKER_ALLOW_NO_PP | HITMARKER_NO_ATTACKSTRING))
     && !(gBattleMons[gBattlerAttacker].status2 & STATUS2_MULTIPLETURNS))
    {
        gBattlescriptCurrInstr = BattleScript_NoPPForMove;
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        return;
    }

    gHitMarker &= ~HITMARKER_ALLOW_NO_PP;

    if (!(gHitMarker & HITMARKER_OBEYS) && !(gBattleMons[gBattlerAttacker].status2 & STATUS2_MULTIPLETURNS))
    {
        i = IsMonDisobedient(); // why use the 'i' variable...?
        switch (i)
        {
        case DISOBEDIENCE_OBEDIENT:
            break;
        case DISOBEDIENCE_OTHER:
            gHitMarker |= HITMARKER_OBEYS;
            return;
        default: // DISOBEDIENCE_IGNORED
            gMoveResultFlags |= MOVE_RESULT_MISSED;
            return;
        }
    }

    gHitMarker |= HITMARKER_OBEYS;

    if (gProtectStructs[gBattlerTarget].bounceMove && gBattleMoves[gCurrentMove].flags & FLAG_MAGIC_COAT_AFFECTED)
    {
        PressurePPLose(gBattlerAttacker, gBattlerTarget, MOVE_MAGIC_COAT);
        gProtectStructs[gBattlerTarget].bounceMove = FALSE;
        BattleScriptPushCursor();
        gBattlescriptCurrInstr = BattleScript_MagicCoatBounce;
        return;
    }

    for (i = 0; i < gBattlersCount; i++)
    {
        if ((gProtectStructs[gBattlerByTurnOrder[i]].stealMove) && gBattleMoves[gCurrentMove].flags & FLAG_SNATCH_AFFECTED)
        {
            PressurePPLose(gBattlerAttacker, gBattlerByTurnOrder[i], MOVE_SNATCH);
            gProtectStructs[gBattlerByTurnOrder[i]].stealMove = FALSE;
            gBattleScripting.battler = gBattlerByTurnOrder[i];
            BattleScriptPushCursor();
            gBattlescriptCurrInstr = BattleScript_SnatchedMove;
            return;
        }
    }

    if (gSpecialStatuses[gBattlerTarget].lightningRodRedirected)
    {
        gSpecialStatuses[gBattlerTarget].lightningRodRedirected = FALSE;
        gLastUsedAbility = ABILITY_LIGHTNING_ROD;
        BattleScriptPushCursor();
        gBattlescriptCurrInstr = BattleScript_TookAttack;
        RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
    }
    else if (DEFENDER_IS_PROTECTED
     && (gCurrentMove != MOVE_CURSE || IS_BATTLER_OF_TYPE(gBattlerAttacker, TYPE_GHOST))
     && ((!IsTwoTurnsMove(gCurrentMove) || (gBattleMons[gBattlerAttacker].status2 & STATUS2_MULTIPLETURNS))))
    {
        CancelMultiTurnMoves(gBattlerAttacker);
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gLastLandedMoves[gBattlerTarget] = 0;
        gLastHitByType[gBattlerTarget] = 0;
        gBattleCommunication[MISS_TYPE] = B_MSG_PROTECTED;
        gBattlescriptCurrInstr++;
    }
    else
    {
        gBattlescriptCurrInstr++;
    }
}

static void JumpIfMoveFailed(u8 adder, u16 move)
{
    const u8 *BS_ptr = gBattlescriptCurrInstr + adder;
    if (gMoveResultFlags & MOVE_RESULT_NO_EFFECT)
    {
        gLastLandedMoves[gBattlerTarget] = 0;
        gLastHitByType[gBattlerTarget] = 0;
        BS_ptr = T1_READ_PTR(gBattlescriptCurrInstr + 1);
    }
    else
    {
        TrySetDestinyBondToHappen();
        if (AbilityBattleEffects(ABILITYEFFECT_ABSORBING, gBattlerTarget, 0, 0, move))
            return;
    }
    gBattlescriptCurrInstr = BS_ptr;
}

static void Cmd_jumpifaffectedbyprotect(void)
{
    if (DEFENDER_IS_PROTECTED)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR, 0);
        gBattleCommunication[MISS_TYPE] = B_MSG_PROTECTED;
    }
    else
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static bool8 JumpIfMoveAffectedByProtect(u16 move)
{
    bool8 affected = FALSE;
    if (DEFENDER_IS_PROTECTED)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
        gBattleCommunication[MISS_TYPE] = B_MSG_PROTECTED;
        affected = TRUE;
    }
    return affected;
}

static bool8 AccuracyCalcHelper(u16 move)
{
    if (gStatuses3[gBattlerTarget] & STATUS3_ALWAYS_HITS && gDisableStructs[gBattlerTarget].battlerWithSureHit == gBattlerAttacker)
    {
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
        return TRUE;
    }

    if (!(gHitMarker & HITMARKER_IGNORE_ON_AIR) && gStatuses3[gBattlerTarget] & STATUS3_ON_AIR)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
        return TRUE;
    }

    gHitMarker &= ~HITMARKER_IGNORE_ON_AIR;

    if (!(gHitMarker & HITMARKER_IGNORE_UNDERGROUND) && gStatuses3[gBattlerTarget] & STATUS3_UNDERGROUND)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
        return TRUE;
    }

    gHitMarker &= ~HITMARKER_IGNORE_UNDERGROUND;

    // Moemon Kai: nothing reaches a Pokémon vanished by SHADOW FORCE
    if (gStatuses3[gBattlerTarget] & STATUS3_PHANTOM)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
        return TRUE;
    }

    if (!(gHitMarker & HITMARKER_IGNORE_UNDERWATER) && gStatuses3[gBattlerTarget] & STATUS3_UNDERWATER)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
        return TRUE;
    }

    gHitMarker &= ~HITMARKER_IGNORE_UNDERWATER;

    if ((WEATHER_HAS_EFFECT && (gBattleWeather & B_WEATHER_RAIN) && gBattleMoves[move].effect == EFFECT_THUNDER)
     || (gBattleMoves[move].effect == EFFECT_ALWAYS_HIT || gBattleMoves[move].effect == EFFECT_VITAL_THROW))
    {
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
        return TRUE;
    }

    return FALSE;
}

static void Cmd_accuracycheck(void)
{
    u16 move = T2_READ_16(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);

    if (move == NO_ACC_CALC || move == NO_ACC_CALC_CHECK_LOCK_ON)
    {
        if (gStatuses3[gBattlerTarget] & STATUS3_ALWAYS_HITS && move == NO_ACC_CALC_CHECK_LOCK_ON && gDisableStructs[gBattlerTarget].battlerWithSureHit == gBattlerAttacker)
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE16BIT;
        else if (gStatuses3[gBattlerTarget] & (STATUS3_ON_AIR | STATUS3_UNDERGROUND | STATUS3_UNDERWATER))
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + 1);
        else if (!JumpIfMoveAffectedByProtect(0))
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE16BIT;
    }
    else
    {
        u8 type, moveAcc, holdEffect, param;
        s8 buff;
        u16 calc;

        if (move == ACC_CURR_MOVE)
            move = gCurrentMove;

        GET_MOVE_TYPE(move, type);

        if (JumpIfMoveAffectedByProtect(move))
            return;
        if (AccuracyCalcHelper(move))
            return;
        if (MP_Gen4_IgnoresAccuracy(move, gBattlerAttacker, gBattlerTarget))   // Moemon Kai: NO GUARD
        {
            JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
            return;
        }

        if ((gBattleMons[gBattlerTarget].status2 & STATUS2_FORESIGHT) || gGen4Battlers[gBattlerTarget].miracleEye)
        {
            u8 acc = gBattleMons[gBattlerAttacker].statStages[STAT_ACC];
            buff = acc;
        }
        else
        {
            u8 acc = gBattleMons[gBattlerAttacker].statStages[STAT_ACC];
            buff = acc + DEFAULT_STAT_STAGE - gBattleMons[gBattlerTarget].statStages[STAT_EVASION];
        }

        if (buff < MIN_STAT_STAGE)
            buff = MIN_STAT_STAGE;
        if (buff > MAX_STAT_STAGE)
            buff = MAX_STAT_STAGE;

        moveAcc = gBattleMoves[move].accuracy;
        // check Thunder on sunny weather
        if (WEATHER_HAS_EFFECT && gBattleWeather & B_WEATHER_SUN && gBattleMoves[move].effect == EFFECT_THUNDER)
            moveAcc = 50;

        calc = sAccuracyStageRatios[buff].dividend * moveAcc;
        calc /= sAccuracyStageRatios[buff].divisor;

        if (gBattleMons[gBattlerAttacker].ability == ABILITY_COMPOUND_EYES)
            calc = (calc * 130) / 100; // 1.3 compound eyes boost
        if (WEATHER_HAS_EFFECT && MP_Gen4_TargetAbility(gBattlerAttacker, gBattlerTarget) == ABILITY_SAND_VEIL && gBattleWeather & B_WEATHER_SANDSTORM)
            calc = (calc * 80) / 100; // 1.2 sand veil loss
        if (gBattleMons[gBattlerAttacker].ability == ABILITY_HUSTLE && MP_IsPhysicalMove(move, type))
            calc = (calc * 80) / 100; // 1.2 hustle loss
        calc = MP_Gen4_Accuracy(move, gBattlerAttacker, gBattlerTarget, calc);   // Moemon Kai: Gen 4
        calc = MP_Gen59_Accuracy(gBattlerAttacker, gBattlerTarget, move, calc);  // Moemon Kai: Gen 5-9

        if (gBattleMons[gBattlerTarget].item == ITEM_ENIGMA_BERRY)
        {
            holdEffect = gEnigmaBerries[gBattlerTarget].holdEffect;
            param = gEnigmaBerries[gBattlerTarget].holdEffectParam;
        }
        else
        {
            holdEffect = GetItemHoldEffect(gBattleMons[gBattlerTarget].item);
            param = GetItemHoldEffectParam(gBattleMons[gBattlerTarget].item);
        }

        gPotentialItemEffectBattler = gBattlerTarget;

        if (holdEffect == HOLD_EFFECT_EVASION_UP)
            calc = (calc * (100 - param)) / 100;

        // final calculation
        if ((Random() % 100 + 1) > calc)
        {
            gMoveResultFlags |= MOVE_RESULT_MISSED;
            if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
             && (gBattleMoves[move].target == MOVE_TARGET_BOTH || gBattleMoves[move].target == MOVE_TARGET_FOES_AND_ALLY))
                gBattleCommunication[MISS_TYPE] = B_MSG_AVOIDED_ATK;
            else
                gBattleCommunication[MISS_TYPE] = B_MSG_MISSED;

            CheckWonderGuardAndLevitate();
        }
        JumpIfMoveFailed(DSIZE8BIT + DSIZEPTR + DSIZE16BIT, move);
    }
}

static void Cmd_attackstring(void)
{
    if (gBattleControllerExecFlags)
        return;

    if (!(gHitMarker & (HITMARKER_NO_ATTACKSTRING | HITMARKER_ATTACKSTRING_PRINTED)))
    {
        PrepareStringBattle(STRINGID_USEDMOVE, gBattlerAttacker);
        gHitMarker |= HITMARKER_ATTACKSTRING_PRINTED;
    }
    gBattlescriptCurrInstr++;
    gBattleCommunication[MSG_DISPLAY] = 0;
}

static void Cmd_ppreduce(void)
{
    s32 ppToDeduct = 1;

    if (gBattleControllerExecFlags)
        return;

    if (!gSpecialStatuses[gBattlerAttacker].ppNotAffectedByPressure)
    {
        switch (gBattleMoves[gCurrentMove].target)
        {
        case MOVE_TARGET_FOES_AND_ALLY:
            ppToDeduct += AbilityBattleEffects(ABILITYEFFECT_COUNT_ON_FIELD, gBattlerAttacker, ABILITY_PRESSURE, 0, 0);
            break;
        case MOVE_TARGET_BOTH:
        case MOVE_TARGET_OPPONENTS_FIELD:
            ppToDeduct += AbilityBattleEffects(ABILITYEFFECT_COUNT_OTHER_SIDE, gBattlerAttacker, ABILITY_PRESSURE, 0, 0);
            break;
        default:
            if (gBattlerAttacker != gBattlerTarget && gBattleMons[gBattlerTarget].ability == ABILITY_PRESSURE)
                ppToDeduct++;
            break;
        }
    }

    if (!(gHitMarker & (HITMARKER_NO_PPDEDUCT | HITMARKER_NO_ATTACKSTRING)) && gBattleMons[gBattlerAttacker].pp[gCurrMovePos])
    {
        gProtectStructs[gBattlerAttacker].notFirstStrike = 1;

        if (gBattleMons[gBattlerAttacker].pp[gCurrMovePos] > ppToDeduct)
            gBattleMons[gBattlerAttacker].pp[gCurrMovePos] -= ppToDeduct;
        else
            gBattleMons[gBattlerAttacker].pp[gCurrMovePos] = 0;

        if (MOVE_IS_PERMANENT(gBattlerAttacker, gCurrMovePos))
        {
            gActiveBattler = gBattlerAttacker;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_PPMOVE1_BATTLE + gCurrMovePos, 0,
                                         sizeof(gBattleMons[gBattlerAttacker].pp[gCurrMovePos]),
                                         &gBattleMons[gBattlerAttacker].pp[gCurrMovePos]);
            MarkBattlerForControllerExec(gBattlerAttacker);
        }
    }

    gHitMarker &= ~HITMARKER_NO_PPDEDUCT;
    gBattlescriptCurrInstr++;
}

static void Cmd_critcalc(void)
{
    u8 holdEffect;
    u16 item, critChance;

    item = gBattleMons[gBattlerAttacker].item;

    if (item == ITEM_ENIGMA_BERRY)
        holdEffect = gEnigmaBerries[gBattlerAttacker].holdEffect;
    else
        holdEffect = GetItemHoldEffect(item);

    gPotentialItemEffectBattler = gBattlerAttacker;

    critChance  = 2 * ((gBattleMons[gBattlerAttacker].status2 & STATUS2_FOCUS_ENERGY) != 0)
                + (gBattleMoves[gCurrentMove].effect == EFFECT_HIGH_CRITICAL)
                + (gBattleMoves[gCurrentMove].effect == EFFECT_SKY_ATTACK)
                + (gBattleMoves[gCurrentMove].effect == EFFECT_BLAZE_KICK)
                + (gBattleMoves[gCurrentMove].effect == EFFECT_POISON_TAIL)
                + (holdEffect == HOLD_EFFECT_SCOPE_LENS)
                + 2 * (holdEffect == HOLD_EFFECT_LUCKY_PUNCH && gBattleMons[gBattlerAttacker].species == SPECIES_CHANSEY)
                + 2 * (holdEffect == HOLD_EFFECT_STICK && gBattleMons[gBattlerAttacker].species == SPECIES_FARFETCHD)
                + MP_Gen4_CritStage(gBattlerAttacker);   // Moemon Kai: SUPER LUCK, RAZOR CLAW

    if (critChance >= ARRAY_COUNT(sCriticalHitChance))
        critChance = ARRAY_COUNT(sCriticalHitChance) - 1;

    if ((MP_Gen4_TargetAbility(gBattlerAttacker, gBattlerTarget) != ABILITY_BATTLE_ARMOR && MP_Gen4_TargetAbility(gBattlerAttacker, gBattlerTarget) != ABILITY_SHELL_ARMOR)
     && !(gStatuses3[gBattlerAttacker] & STATUS3_CANT_SCORE_A_CRIT)
     && !gGen4Sides[GetBattlerSide(gBattlerTarget)].luckyChant   // Moemon Kai: LUCKY CHANT
     && !(gBattleTypeFlags & (BATTLE_TYPE_WALLY_TUTORIAL | BATTLE_TYPE_FIRST_BATTLE))
     && (MP_Gen59_AlwaysCrit(gCurrentMove, gBattlerAttacker) || !(Random() % sCriticalHitChance[critChance])   // Moemon Kai: STORM THROW...
         || Orre_Shadow_HyperCrit()))   // Moemon Kai: SHADOW RUSH in HYPER MODE (Colosseum's fight_seq.c: 90%)
        gCritMultiplier = MP_Gen4_CritMultiplier(gBattlerAttacker);   // Moemon Kai: SNIPER
    else
        gCritMultiplier = 1;

    gBattlescriptCurrInstr++;
}

static void Cmd_damagecalc(void)
{
    u16 sideStatus = gSideStatuses[GET_BATTLER_SIDE(gBattlerTarget)];
    gBattleMoveDamage = CalculateBaseDamage(&gBattleMons[gBattlerAttacker], &gBattleMons[gBattlerTarget], gCurrentMove,
                                            sideStatus, gDynamicBasePower,
                                            gBattleStruct->dynamicMoveType, gBattlerAttacker, gBattlerTarget);
    gBattleMoveDamage = gBattleMoveDamage * gCritMultiplier * gBattleScripting.dmgMultiplier;

    if (gStatuses3[gBattlerAttacker] & STATUS3_CHARGED_UP && gBattleMoves[gCurrentMove].type == TYPE_ELECTRIC)
        gBattleMoveDamage *= 2;
    if (gProtectStructs[gBattlerAttacker].helpingHand)
        gBattleMoveDamage = gBattleMoveDamage * 15 / 10;

    gBattlescriptCurrInstr++;
}

void AI_CalcDmg(u8 attacker, u8 defender)
{
    u16 sideStatus = gSideStatuses[GET_BATTLER_SIDE(defender)];
    gBattleMoveDamage = CalculateBaseDamage(&gBattleMons[attacker], &gBattleMons[defender], gCurrentMove,
                                            sideStatus, gDynamicBasePower,
                                            gBattleStruct->dynamicMoveType, attacker, defender);
    gDynamicBasePower = 0;
    gBattleMoveDamage = gBattleMoveDamage * gCritMultiplier * gBattleScripting.dmgMultiplier;

    if (gStatuses3[attacker] & STATUS3_CHARGED_UP && gBattleMoves[gCurrentMove].type == TYPE_ELECTRIC)
        gBattleMoveDamage *= 2;
    if (gProtectStructs[attacker].helpingHand)
        gBattleMoveDamage = gBattleMoveDamage * 15 / 10;
}

static void ModulateDmgByType(u8 multiplier)
{
    gBattleMoveDamage = gBattleMoveDamage * multiplier / 10;
    if (gBattleMoveDamage == 0 && multiplier != 0)
        gBattleMoveDamage = 1;

    switch (multiplier)
    {
    case TYPE_MUL_NO_EFFECT:
        gMoveResultFlags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
        gMoveResultFlags &= ~MOVE_RESULT_NOT_VERY_EFFECTIVE;
        gMoveResultFlags &= ~MOVE_RESULT_SUPER_EFFECTIVE;
        break;
    case TYPE_MUL_NOT_EFFECTIVE:
        if (gBattleMoves[gCurrentMove].power && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
        {
            if (gMoveResultFlags & MOVE_RESULT_SUPER_EFFECTIVE)
                gMoveResultFlags &= ~MOVE_RESULT_SUPER_EFFECTIVE;
            else
                gMoveResultFlags |= MOVE_RESULT_NOT_VERY_EFFECTIVE;
        }
        break;
    case TYPE_MUL_SUPER_EFFECTIVE:
        if (gBattleMoves[gCurrentMove].power && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
        {
            if (gMoveResultFlags & MOVE_RESULT_NOT_VERY_EFFECTIVE)
                gMoveResultFlags &= ~MOVE_RESULT_NOT_VERY_EFFECTIVE;
            else
                gMoveResultFlags |= MOVE_RESULT_SUPER_EFFECTIVE;
        }
        break;
    }
}

// Moemon Kai: GROUND moves miss a LEVITATE / MAGNET RISE target (not under GRAVITY or holding an IRON BALL)
static bool8 Gen4GroundImmune(u8 attacker, u8 target)
{
    if (gGen4Field.gravity || MP_Gen4_HoldEffect(target) == HOLD_EFFECT_IRON_BALL)
        return FALSE;
    if (gGen59Battlers[target].smackedDown)
        return FALSE;   // SMACK DOWN, THOUSAND ARROWS
    return gGen4Battlers[target].magnetRise || MP_Gen4_TargetAbility(attacker, target) == ABILITY_LEVITATE
        || MP_Gen59_HoldsItem(target, ITEM_AIR_BALLOON);
}

// Moemon Kai: type chart entries Gen 4 skips: GROUND on FLYING under GRAVITY / IRON BALL, PSYCHIC on DARK after
// MIRACLE EYE, anything on a ROOSTing Pokémon's FLYING type
static bool8 Gen4SkipTypeEntry(s32 i, u8 attacker, u8 target)
{
    u8 atk = TYPE_EFFECT_ATK_TYPE(i), def = TYPE_EFFECT_DEF_TYPE(i);
    if (def == TYPE_FLYING && gGen4Battlers[target].roosted)
        return TRUE;
    if (atk == TYPE_GROUND && def == TYPE_FLYING && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NO_EFFECT
     && (gGen4Field.gravity || MP_Gen4_HoldEffect(target) == HOLD_EFFECT_IRON_BALL))
        return TRUE;
    if (atk == TYPE_PSYCHIC && def == TYPE_DARK && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NO_EFFECT && gGen4Battlers[target].miracleEye)
        return TRUE;
    return FALSE;
}

static void Cmd_typecalc(void)
{
    s32 i = 0;
    u8 moveType;

    if (gCurrentMove == MOVE_STRUGGLE)
    {
        gBattlescriptCurrInstr++;
        return;
    }

    GET_MOVE_TYPE(gCurrentMove, moveType);

    // check stab
    gBattleMoveDamage = MP_Gimmick_Stab(gBattleMoveDamage, gBattlerAttacker, moveType);   // Moemon Kai: ADAPTABILITY, TERA

    if (moveType == TYPE_GROUND && Gen4GroundImmune(gBattlerAttacker, gBattlerTarget))   // Moemon Kai: MAGNET RISE, MOLD BREAKER, GRAVITY
    {
        gLastUsedAbility = gBattleMons[gBattlerTarget].ability;
        gMoveResultFlags |= (MOVE_RESULT_MISSED | MOVE_RESULT_DOESNT_AFFECT_FOE);
        gLastLandedMoves[gBattlerTarget] = 0;
        gLastHitByType[gBattlerTarget] = 0;
        gBattleCommunication[MISS_TYPE] = B_MSG_GROUND_MISS;
        RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
    }
    else
    {
        while (TYPE_EFFECT_ATK_TYPE(i) != TYPE_ENDTABLE)
        {
            if (TYPE_EFFECT_ATK_TYPE(i) == TYPE_FORESIGHT)
            {
                if ((gBattleMons[gBattlerTarget].status2 & STATUS2_FORESIGHT) || gBattleMons[gBattlerAttacker].ability == ABILITY_SCRAPPY)
                    break;
                i += 3;
                continue;
            }
            else if (TYPE_EFFECT_ATK_TYPE(i) == moveType && !Gen4SkipTypeEntry(i, gBattlerAttacker, gBattlerTarget))
            {
                // check type1
                if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[0])
                    ModulateDmgByType(TYPE_EFFECT_MULTIPLIER(i));
                // check type2
                if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[1] &&
                    gBattleMons[gBattlerTarget].types[0] != gBattleMons[gBattlerTarget].types[1])
                    ModulateDmgByType(TYPE_EFFECT_MULTIPLIER(i));
            }
            i += 3;
        }
    }

    if (MP_Gen4_TargetAbility(gBattlerAttacker, gBattlerTarget) == ABILITY_WONDER_GUARD && AttacksThisTurn(gBattlerAttacker, gCurrentMove) == 2
     && (!(gMoveResultFlags & MOVE_RESULT_SUPER_EFFECTIVE) || ((gMoveResultFlags & (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)) == (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)))
     && gBattleMoves[gCurrentMove].power)
    {
        gLastUsedAbility = ABILITY_WONDER_GUARD;
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gLastLandedMoves[gBattlerTarget] = 0;
        gLastHitByType[gBattlerTarget] = 0;
        gBattleCommunication[MISS_TYPE] = B_MSG_AVOIDED_DMG;
        RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
    }
    if (gMoveResultFlags & MOVE_RESULT_DOESNT_AFFECT_FOE)
        gProtectStructs[gBattlerAttacker].targetNotAffected = 1;
    // Moemon Kai: Gen 4's last multipliers (LIFE ORB, EXPERT BELT, TINTED LENS, FILTER...)
    gBattleMoveDamage = MP_Gen4_FinalDamage(gBattleMoveDamage, gCurrentMove, moveType, gBattlerAttacker, gBattlerTarget, gMoveResultFlags);

    gBattlescriptCurrInstr++;
}

static void CheckWonderGuardAndLevitate(void)
{
    u8 flags = 0;
    s32 i = 0;
    u8 moveType;

    if (gCurrentMove == MOVE_STRUGGLE || !gBattleMoves[gCurrentMove].power)
        return;

    GET_MOVE_TYPE(gCurrentMove, moveType);

    if (gBattleMons[gBattlerTarget].ability == ABILITY_LEVITATE && moveType == TYPE_GROUND)
    {
        gLastUsedAbility = ABILITY_LEVITATE;
        gBattleCommunication[MISS_TYPE] = B_MSG_GROUND_MISS;
        RecordAbilityBattle(gBattlerTarget, ABILITY_LEVITATE);
        return;
    }

    while (TYPE_EFFECT_ATK_TYPE(i) != TYPE_ENDTABLE)
    {
        if (TYPE_EFFECT_ATK_TYPE(i) == TYPE_FORESIGHT)
        {
            if (gBattleMons[gBattlerTarget].status2 & STATUS2_FORESIGHT)
                break;
            i += 3;
            continue;
        }
        if (TYPE_EFFECT_ATK_TYPE(i) == moveType)
        {
            // check no effect
            if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[0]
                && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NO_EFFECT)
            {
                gMoveResultFlags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
                gProtectStructs[gBattlerAttacker].targetNotAffected = 1;
            }
            if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[1] &&
                gBattleMons[gBattlerTarget].types[0] != gBattleMons[gBattlerTarget].types[1] &&
                TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NO_EFFECT)
            {
                gMoveResultFlags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
                gProtectStructs[gBattlerAttacker].targetNotAffected = 1;
            }

            // check super effective
            if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[0] && TYPE_EFFECT_MULTIPLIER(i) == 20)
                flags |= 1;
            if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[1]
             && gBattleMons[gBattlerTarget].types[0] != gBattleMons[gBattlerTarget].types[1]
             && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_SUPER_EFFECTIVE)
                flags |= 1;

            // check not very effective
            if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[0] && TYPE_EFFECT_MULTIPLIER(i) == 5)
                flags |= 2;
            if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[1]
             && gBattleMons[gBattlerTarget].types[0] != gBattleMons[gBattlerTarget].types[1]
             && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NOT_EFFECTIVE)
                flags |= 2;
        }
        i += 3;
    }

    if (MP_Gen4_TargetAbility(gBattlerAttacker, gBattlerTarget) == ABILITY_WONDER_GUARD && AttacksThisTurn(gBattlerAttacker, gCurrentMove) == 2)
    {
        if (((flags & 2) || !(flags & 1)) && gBattleMoves[gCurrentMove].power)
        {
            gLastUsedAbility = ABILITY_WONDER_GUARD;
            gBattleCommunication[MISS_TYPE] = B_MSG_AVOIDED_DMG;
            RecordAbilityBattle(gBattlerTarget, ABILITY_WONDER_GUARD);
        }
    }
}

// Same as ModulateDmgByType except different arguments
static void ModulateDmgByType2(u8 multiplier, u16 move, u8 *flags)
{
    gBattleMoveDamage = gBattleMoveDamage * multiplier / 10;
    if (gBattleMoveDamage == 0 && multiplier != 0)
        gBattleMoveDamage = 1;

    switch (multiplier)
    {
    case TYPE_MUL_NO_EFFECT:
        *flags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
        *flags &= ~MOVE_RESULT_NOT_VERY_EFFECTIVE;
        *flags &= ~MOVE_RESULT_SUPER_EFFECTIVE;
        break;
    case TYPE_MUL_NOT_EFFECTIVE:
        if (gBattleMoves[move].power && !(*flags & MOVE_RESULT_NO_EFFECT))
        {
            if (*flags & MOVE_RESULT_SUPER_EFFECTIVE)
                *flags &= ~MOVE_RESULT_SUPER_EFFECTIVE;
            else
                *flags |= MOVE_RESULT_NOT_VERY_EFFECTIVE;
        }
        break;
    case TYPE_MUL_SUPER_EFFECTIVE:
        if (gBattleMoves[move].power && !(*flags & MOVE_RESULT_NO_EFFECT))
        {
            if (*flags & MOVE_RESULT_NOT_VERY_EFFECTIVE)
                *flags &= ~MOVE_RESULT_NOT_VERY_EFFECTIVE;
            else
                *flags |= MOVE_RESULT_SUPER_EFFECTIVE;
        }
        break;
    }
}

u8 TypeCalc(u16 move, u8 attacker, u8 defender)
{
    s32 i = 0;
    u8 flags = 0;
    u8 moveType;

    if (move == MOVE_STRUGGLE)
        return 0;

    moveType = gBattleMoves[move].type;

    // check stab
    if (IS_BATTLER_OF_TYPE(attacker, moveType))
    {
        gBattleMoveDamage = gBattleMoveDamage * 15;
        gBattleMoveDamage = gBattleMoveDamage / 10;
    }

    if (gBattleMons[defender].ability == ABILITY_LEVITATE && moveType == TYPE_GROUND)
    {
        flags |= (MOVE_RESULT_MISSED | MOVE_RESULT_DOESNT_AFFECT_FOE);
    }
    else
    {
        while (TYPE_EFFECT_ATK_TYPE(i) != TYPE_ENDTABLE)
        {
            if (TYPE_EFFECT_ATK_TYPE(i) == TYPE_FORESIGHT)
            {
                if (gBattleMons[defender].status2 & STATUS2_FORESIGHT)
                    break;
                i += 3;
                continue;
            }

            else if (TYPE_EFFECT_ATK_TYPE(i) == moveType)
            {
                // check type1
                if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[defender].types[0])
                    ModulateDmgByType2(TYPE_EFFECT_MULTIPLIER(i), move, &flags);
                // check type2
                if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[defender].types[1] &&
                    gBattleMons[defender].types[0] != gBattleMons[defender].types[1])
                    ModulateDmgByType2(TYPE_EFFECT_MULTIPLIER(i), move, &flags);
            }
            i += 3;
        }
    }

    if (gBattleMons[defender].ability == ABILITY_WONDER_GUARD && !(flags & MOVE_RESULT_MISSED)
        && AttacksThisTurn(attacker, move) == 2
        && (!(flags & MOVE_RESULT_SUPER_EFFECTIVE) || ((flags & (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)) == (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)))
        && gBattleMoves[move].power)
    {
        flags |= MOVE_RESULT_MISSED;
    }
    return flags;
}

u8 AI_TypeCalc(u16 move, u16 targetSpecies, u16 targetAbility)
{
    s32 i = 0;
    u8 flags = 0;
    u8 type1 = gSpeciesInfo[targetSpecies].types[0], type2 = gSpeciesInfo[targetSpecies].types[1];
    u8 moveType;

    if (move == MOVE_STRUGGLE)
        return 0;

    moveType = gBattleMoves[move].type;

    if (targetAbility == ABILITY_LEVITATE && moveType == TYPE_GROUND)
    {
        flags = MOVE_RESULT_MISSED | MOVE_RESULT_DOESNT_AFFECT_FOE;
    }
    else
    {
        while (TYPE_EFFECT_ATK_TYPE(i) != TYPE_ENDTABLE)
        {
            if (TYPE_EFFECT_ATK_TYPE(i) == TYPE_FORESIGHT)
            {
                i += 3;
                continue;
            }
            if (TYPE_EFFECT_ATK_TYPE(i) == moveType)
            {
                // check type1
                if (TYPE_EFFECT_DEF_TYPE(i) == type1)
                    ModulateDmgByType2(TYPE_EFFECT_MULTIPLIER(i), move, &flags);
                // check type2
                if (TYPE_EFFECT_DEF_TYPE(i) == type2 && type1 != type2)
                    ModulateDmgByType2(TYPE_EFFECT_MULTIPLIER(i), move, &flags);
            }
            i += 3;
        }
    }
    if (targetAbility == ABILITY_WONDER_GUARD
     && (!(flags & MOVE_RESULT_SUPER_EFFECTIVE) || ((flags & (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)) == (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)))
     && gBattleMoves[move].power)
        flags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
    return flags;
}

// Multiplies the damage by a random factor between 85% to 100% inclusive
static inline void ApplyRandomDmgMultiplier(void)
{
    u16 rand = Random();
    u16 randPercent = 100 - (rand % 16);

    if (gBattleMoveDamage != 0)
    {
        gBattleMoveDamage *= randPercent;
        gBattleMoveDamage /= 100;
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;
    }
}

static void UNUSED Unused_ApplyRandomDmgMultiplier(void)
{
    ApplyRandomDmgMultiplier();
}

s32 Maker_LuaDamage(u8 attacker, u8 target, u16 move, s32 damage);   // Moemon Maker M5 (src/maker/maker_luagame.c)

static void Cmd_adjustnormaldamage(void)
{
    u8 holdEffect, param;

    ApplyRandomDmgMultiplier();
    gBattleMoveDamage = Maker_LuaDamage(gBattlerAttacker, gBattlerTarget, gCurrentMove, gBattleMoveDamage);   // Moemon Maker: a Lua OnDamageCalc hook

    if (gBattleMons[gBattlerTarget].item == ITEM_ENIGMA_BERRY)
    {
        holdEffect = gEnigmaBerries[gBattlerTarget].holdEffect;
        param = gEnigmaBerries[gBattlerTarget].holdEffectParam;
    }
    else
    {
        holdEffect = GetItemHoldEffect(gBattleMons[gBattlerTarget].item);
        param = GetItemHoldEffectParam(gBattleMons[gBattlerTarget].item);
    }

    gPotentialItemEffectBattler = gBattlerTarget;

    if (MP_Gen4_FocusSash(gBattlerTarget))   // Moemon Kai: FOCUS SASH
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    if (holdEffect == HOLD_EFFECT_FOCUS_BAND && (Random() % 100) < param)
    {
        RecordItemEffectBattle(gBattlerTarget, holdEffect);
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    }
    if (!(gBattleMons[gBattlerTarget].status2 & STATUS2_SUBSTITUTE)
     && (gBattleMoves[gCurrentMove].effect == EFFECT_FALSE_SWIPE || gProtectStructs[gBattlerTarget].endured || gSpecialStatuses[gBattlerTarget].focusBanded)
     && gBattleMons[gBattlerTarget].hp <= gBattleMoveDamage)
    {
        gBattleMoveDamage = gBattleMons[gBattlerTarget].hp - 1;
        if (gProtectStructs[gBattlerTarget].endured)
        {
            gMoveResultFlags |= MOVE_RESULT_FOE_ENDURED;
        }
        else if (gSpecialStatuses[gBattlerTarget].focusBanded)
        {
            gMoveResultFlags |= MOVE_RESULT_FOE_HUNG_ON;
            gLastUsedItem = gBattleMons[gBattlerTarget].item;
        }
    }
    gBattlescriptCurrInstr++;
}

// The same as adjustnormaldamage except it doesn't check for false swipe move effect.
static void Cmd_adjustnormaldamage2(void)
{
    u8 holdEffect, param;

    ApplyRandomDmgMultiplier();
    gBattleMoveDamage = Maker_LuaDamage(gBattlerAttacker, gBattlerTarget, gCurrentMove, gBattleMoveDamage);   // Moemon Maker: a Lua OnDamageCalc hook

    if (gBattleMons[gBattlerTarget].item == ITEM_ENIGMA_BERRY)
    {
        holdEffect = gEnigmaBerries[gBattlerTarget].holdEffect;
        param = gEnigmaBerries[gBattlerTarget].holdEffectParam;
    }
    else
    {
        holdEffect = GetItemHoldEffect(gBattleMons[gBattlerTarget].item);
        param = GetItemHoldEffectParam(gBattleMons[gBattlerTarget].item);
    }

    gPotentialItemEffectBattler = gBattlerTarget;

    if (MP_Gen4_FocusSash(gBattlerTarget))   // Moemon Kai: FOCUS SASH
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    if (holdEffect == HOLD_EFFECT_FOCUS_BAND && (Random() % 100) < param)
    {
        RecordItemEffectBattle(gBattlerTarget, holdEffect);
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    }
    if (!(gBattleMons[gBattlerTarget].status2 & STATUS2_SUBSTITUTE)
     && (gProtectStructs[gBattlerTarget].endured || gSpecialStatuses[gBattlerTarget].focusBanded)
     && gBattleMons[gBattlerTarget].hp <= gBattleMoveDamage)
    {
        gBattleMoveDamage = gBattleMons[gBattlerTarget].hp - 1;
        if (gProtectStructs[gBattlerTarget].endured)
        {
            gMoveResultFlags |= MOVE_RESULT_FOE_ENDURED;
        }
        else if (gSpecialStatuses[gBattlerTarget].focusBanded)
        {
            gMoveResultFlags |= MOVE_RESULT_FOE_HUNG_ON;
            gLastUsedItem = gBattleMons[gBattlerTarget].item;
        }
    }
    gBattlescriptCurrInstr++;
}

// Moemon Co-op: a move hitting several Pokémon at once takes effect on all of them at once (the user, 2026-11-21).
// Each target's damage is worked out in turn as before, but its hit flash, HP bar, the HP sent to the screens, its
// messages, its added effect and its fainting wait (recMask); after the last target BattleScript_MpSpreadFlush plays
// every flash, then every HP bar together, then each one's messages and effect, then every faint together; the
// battle's usual faint handling (switch-ins, blackouts, the win) follows as it always does.
static struct
{
    bool8 active, flushing;
    u8 recMask, hitMask, hpMask, faintMask, faintShown, effMask, effCertain;
    u8 count, idx;
    u8 order[MAX_BATTLERS_COUNT];
    s16 bar[MAX_BATTLERS_COUNT];
    u8 result[MAX_BATTLERS_COUNT], crit[MAX_BATTLERS_COUNT], effect[MAX_BATTLERS_COUNT];
} sMpSpread;

void MP_Spread_Reset(void)
{
    if (sMpSpread.active && (sMpSpread.hpMask || sMpSpread.recMask))
        MPNet_Log("battle: spread left unshown (rec %x hp %x)", sMpSpread.recMask, sMpSpread.hpMask);
    memset(&sMpSpread, 0, sizeof(sMpSpread));
}

// waiting: the battler's visuals are held for the flush (its own damage only: BS_TARGET of this move)
static bool8 MpSpreadHolds(u8 battler)
{
    return sMpSpread.active && !sMpSpread.flushing && battler == gBattlerTarget && battler < MAX_BATTLERS_COUNT;
}

static void MpSpreadNote(u8 battler)
{
    if (!(sMpSpread.recMask & gBitTable[battler]) && sMpSpread.count < MAX_BATTLERS_COUNT)
    {
        sMpSpread.recMask |= gBitTable[battler];
        sMpSpread.order[sMpSpread.count++] = battler;
    }
    sMpSpread.result[battler] = gMoveResultFlags;
    sMpSpread.crit[battler] = gCritMultiplier;
}

// at the move's first animation: a damaging move for two or more of the foes (or everyone) in a Double / Triple Battle
static void MpSpreadStart(void)
{
    u8 i, n = 0, tgt = gBattleMoves[gCurrentMove].target;
    if (sMpSpread.active || !(gBattleTypeFlags & BATTLE_TYPE_DOUBLE) || gBattleMoves[gCurrentMove].power == 0
        || gMultiHitCounter > 1 || !(tgt & (MOVE_TARGET_BOTH | MOVE_TARGET_FOES_AND_ALLY)))
        return;
    for (i = 0; i < gBattlersCount; i++)
    {
        if (i == gBattlerAttacker || (gAbsentBattlerFlags & gBitTable[i]) || gBattleMons[i].hp == 0)
            continue;
        if ((tgt & MOVE_TARGET_BOTH) && !(tgt & MOVE_TARGET_FOES_AND_ALLY) && GetBattlerSide(i) == GetBattlerSide(gBattlerAttacker))
            continue;
        n++;
    }
    if (n < 2)
        return;
    memset(&sMpSpread, 0, sizeof(sMpSpread));
    sMpSpread.active = TRUE;
    MPNet_Log("battle: move %u holds its %u targets' hits", gCurrentMove, n);
}

static void Cmd_attackanimation(void)
{
    if (gBattleControllerExecFlags)
        return;
    MpSpreadStart();

    if ((gHitMarker & HITMARKER_NO_ANIMATIONS) && (gCurrentMove != MOVE_TRANSFORM && gCurrentMove != MOVE_SUBSTITUTE))
    {
        BattleScriptPush(gBattlescriptCurrInstr + 1);
        gBattlescriptCurrInstr = BattleScript_Pausex20;
        gBattleScripting.animTurn++;
        gBattleScripting.animTargetsHit++;
    }
    else
    {
        if ((gBattleMoves[gCurrentMove].target & MOVE_TARGET_BOTH
            || gBattleMoves[gCurrentMove].target & MOVE_TARGET_FOES_AND_ALLY
            || gBattleMoves[gCurrentMove].target & MOVE_TARGET_DEPENDS)
            && gBattleScripting.animTargetsHit)
        {
            gBattlescriptCurrInstr++;
            return;
        }
        if (!(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
        {
            u8 multihit;

            gActiveBattler = gBattlerAttacker;

            if (gBattleMons[gBattlerTarget].status2 & STATUS2_SUBSTITUTE)
            {
                multihit = gMultiHitCounter;
            }
            else if (gMultiHitCounter != 0 && gMultiHitCounter != 1)
            {
                if (gBattleMons[gBattlerTarget].hp <= gBattleMoveDamage)
                    multihit = 1;
                else
                    multihit = gMultiHitCounter;
            }
            else
            {
                multihit = gMultiHitCounter;
            }

            BtlController_EmitMoveAnimation(B_COMM_TO_CONTROLLER, gCurrentMove, gBattleScripting.animTurn, gBattleMovePower, gBattleMoveDamage, gBattleMons[gBattlerAttacker].friendship, &gDisableStructs[gBattlerAttacker], multihit);
            gBattleScripting.animTurn++;
            gBattleScripting.animTargetsHit++;
            MarkBattlerForControllerExec(gBattlerAttacker);
            gBattlescriptCurrInstr++;
        }
        else
        {
            BattleScriptPush(gBattlescriptCurrInstr + 1);
            gBattlescriptCurrInstr = BattleScript_Pausex20;
        }
    }
}

static void Cmd_waitanimation(void)
{
    if (gBattleControllerExecFlags == 0)
        gBattlescriptCurrInstr++;
}

static void Cmd_healthbarupdate(void)
{
    if (gBattleControllerExecFlags)
        return;

    if (!(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

        if (gBattleMons[gActiveBattler].status2 & STATUS2_SUBSTITUTE && gDisableStructs[gActiveBattler].substituteHP && !(gHitMarker & HITMARKER_IGNORE_SUBSTITUTE))
        {
            PrepareStringBattle(STRINGID_SUBSTITUTEDAMAGED, gActiveBattler);
        }
        else
        {
            s16 healthValue;

            s32 currDmg = gBattleMoveDamage;
            s32 maxPossibleDmgValue = 10000; // not present in R/S, ensures that huge damage values don't change sign

            if (currDmg <= maxPossibleDmgValue)
                healthValue = currDmg;
            else
                healthValue = maxPossibleDmgValue;

            if (MpSpreadHolds(gActiveBattler))
            {
                MpSpreadNote(gActiveBattler);   // (its bar goes down with the others')
                sMpSpread.bar[gActiveBattler] = healthValue;
            }
            else
            {
            BtlController_EmitHealthBarUpdate(B_COMM_TO_CONTROLLER, healthValue);
            MarkBattlerForControllerExec(gActiveBattler);
            }

            if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER && gBattleMoveDamage > 0)
                gBattleResults.playerMonWasDamaged = TRUE;
        }
    }

    gBattlescriptCurrInstr += 2;
}

// Update the active battler's HP and various HP trackers (Substitute, Bide, etc.)
static void Cmd_datahpupdate(void)
{
    u32 moveType;

    if (gBattleControllerExecFlags)
        return;

    // moveType will be used later to record for Counter/Mirror Coat whether this was physical or special damage.
    // For moves with a dynamic type that have F_DYNAMIC_TYPE_IGNORE_PHYSICALITY set (in vanilla, just Hidden Power) this will ignore
    // the dynamic type and use the move's base type instead, meaning (as a Normal type) Hidden Power will only ever trigger Counter.
    // It also means that Hidden Power Fire is unable to defrost targets.
    if (gBattleStruct->dynamicMoveType == 0)
        moveType = gBattleMoves[gCurrentMove].type;
    else if (!(gBattleStruct->dynamicMoveType & F_DYNAMIC_TYPE_IGNORE_PHYSICALITY))
        moveType = gBattleStruct->dynamicMoveType & DYNAMIC_TYPE_MASK;
    else
        moveType = gBattleMoves[gCurrentMove].type;

    if (!(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        if (gMpTestGodMode && GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER && gBattleMoveDamage > 0)
            gBattleMoveDamage = 0;   // Moemon Kai: tests' `mp godmode` (src/mp_debug.c): the player's side takes no damage
        if (gBattleMons[gActiveBattler].status2 & STATUS2_SUBSTITUTE && gDisableStructs[gActiveBattler].substituteHP && !(gHitMarker & HITMARKER_IGNORE_SUBSTITUTE))
        {
            // Target has an active Substitute, deal damage to that instead.
            if (gDisableStructs[gActiveBattler].substituteHP >= gBattleMoveDamage)
            {
                if (gSpecialStatuses[gActiveBattler].shellBellDmg == 0)
                    gSpecialStatuses[gActiveBattler].shellBellDmg = gBattleMoveDamage;
                gDisableStructs[gActiveBattler].substituteHP -= gBattleMoveDamage;
                gHpDealt = gBattleMoveDamage;
            }
            else
            {
                // Substitute has less HP than the damage dealt, set its HP to 0.
                if (gSpecialStatuses[gActiveBattler].shellBellDmg == 0)
                    gSpecialStatuses[gActiveBattler].shellBellDmg = gDisableStructs[gActiveBattler].substituteHP;
                gHpDealt = gDisableStructs[gActiveBattler].substituteHP;
                gDisableStructs[gActiveBattler].substituteHP = 0;
            }

            if (gDisableStructs[gActiveBattler].substituteHP == 0)
            {
                // Substitute fades
                gBattlescriptCurrInstr += 2;
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_SubstituteFade;
                return;
            }
        }
        else
        {
            gHitMarker &= ~HITMARKER_IGNORE_SUBSTITUTE;
            if (gBattleMoveDamage < 0)
            {
                // Negative damage is HP gain
                gBattleMons[gActiveBattler].hp += -gBattleMoveDamage;
                if (gBattleMons[gActiveBattler].hp > gBattleMons[gActiveBattler].maxHP)
                    gBattleMons[gActiveBattler].hp = gBattleMons[gActiveBattler].maxHP;
            }
            else
            {
                if (gHitMarker & HITMARKER_IGNORE_BIDE)
                {
                    gHitMarker &= ~HITMARKER_IGNORE_BIDE;
                }
                else
                {
                    // Record damage/attacker for Bide
                    gBideDmg[gActiveBattler] += gBattleMoveDamage;
                    if (gBattlescriptCurrInstr[1] == BS_TARGET)
                        gBideTarget[gActiveBattler] = gBattlerAttacker;
                    else
                        gBideTarget[gActiveBattler] = gBattlerTarget;
                }

                // Deal damage to the battler
                if (gBattleMons[gActiveBattler].hp > gBattleMoveDamage)
                {
                    gBattleMons[gActiveBattler].hp -= gBattleMoveDamage;
                    gHpDealt = gBattleMoveDamage;
                }
                else
                {
                    gHpDealt = gBattleMons[gActiveBattler].hp;
                    gBattleMons[gActiveBattler].hp = 0;
                }

                // Record damage for Shell Bell
                if (gSpecialStatuses[gActiveBattler].shellBellDmg == 0 && !(gHitMarker & HITMARKER_PASSIVE_HP_UPDATE))
                    gSpecialStatuses[gActiveBattler].shellBellDmg = gHpDealt;

                // Note: While physicalDmg/specialDmg below are only distinguished between for Counter/Mirror Coat, they are
                //       used in combination as general damage trackers for other purposes. specialDmg is additionally used
                //       to help determine if a fire move should defrost the target.
                if (!(gHitMarker & HITMARKER_PASSIVE_HP_UPDATE) && gCurrentMove != MOVE_PAIN_SPLIT)
                    MP_Gen4_OnDamaged(gActiveBattler, gBattlescriptCurrInstr[1] == BS_TARGET ? gBattlerAttacker : gBattlerTarget, gHpDealt);   // Moemon Kai
                if (MP_IsPhysicalMove(gCurrentMove, moveType) && !(gHitMarker & HITMARKER_PASSIVE_HP_UPDATE) && gCurrentMove != MOVE_PAIN_SPLIT)
                {
                    // Record physical damage/attacker for Counter
                    gProtectStructs[gActiveBattler].physicalDmg = gHpDealt;
                    gSpecialStatuses[gActiveBattler].physicalDmg = gHpDealt;
                    if (gBattlescriptCurrInstr[1] == BS_TARGET)
                    {
                        gProtectStructs[gActiveBattler].physicalBattlerId = gBattlerAttacker;
                        gSpecialStatuses[gActiveBattler].physicalBattlerId = gBattlerAttacker;
                    }
                    else
                    {
                        gProtectStructs[gActiveBattler].physicalBattlerId = gBattlerTarget;
                        gSpecialStatuses[gActiveBattler].physicalBattlerId = gBattlerTarget;
                    }
                }
                else if (!MP_IsPhysicalMove(gCurrentMove, moveType) && !(gHitMarker & HITMARKER_PASSIVE_HP_UPDATE))
                {
                    // Record special damage/attacker for Mirror Coat
                    gProtectStructs[gActiveBattler].specialDmg = gHpDealt;
                    gSpecialStatuses[gActiveBattler].specialDmg = gHpDealt;
                    if (gBattlescriptCurrInstr[1] == BS_TARGET)
                    {
                        gProtectStructs[gActiveBattler].specialBattlerId = gBattlerAttacker;
                        gSpecialStatuses[gActiveBattler].specialBattlerId = gBattlerAttacker;
                    }
                    else
                    {
                        gProtectStructs[gActiveBattler].specialBattlerId = gBattlerTarget;
                        gSpecialStatuses[gActiveBattler].specialBattlerId = gBattlerTarget;
                    }
                }
            }
            gHitMarker &= ~HITMARKER_PASSIVE_HP_UPDATE;

            // Send updated HP
            if (MpSpreadHolds(gActiveBattler) && (sMpSpread.recMask & gBitTable[gActiveBattler]))
            {
                sMpSpread.hpMask |= gBitTable[gActiveBattler];   // (sent once its bar has gone down)
            }
            else
            {
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HP_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].hp), &gBattleMons[gActiveBattler].hp);
            MarkBattlerForControllerExec(gActiveBattler);
            }
        }
    }
    else
    {
        // MOVE_RESULT_NO_EFFECT was set
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        if (gSpecialStatuses[gActiveBattler].shellBellDmg == 0)
            gSpecialStatuses[gActiveBattler].shellBellDmg = IGNORE_SHELL_BELL;
    }
    gBattlescriptCurrInstr += 2;
}

static void Cmd_critmessage(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        if (MpSpreadHolds(gBattlerTarget) && (sMpSpread.recMask & gBitTable[gBattlerTarget]))
        {
            gBattlescriptCurrInstr++;   // (said after every HP bar has gone down)
            return;
        }
        if (gCritMultiplier >= 2 && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
        {
            PrepareStringBattle(sMpSpread.flushing && sMpSpread.count > 1 ? STRINGID_MP_CRIT_ON : STRINGID_CRITICALHIT, gBattlerAttacker);
            gBattleCommunication[MSG_DISPLAY] = 1;
        }
        gBattlescriptCurrInstr++;
    }
}

static void Cmd_effectivenesssound(void)
{
    if (gBattleControllerExecFlags)
        return;
    if (sMpSpread.active && !sMpSpread.flushing)
    {
        gBattlescriptCurrInstr++;   // (one sound with the flashes: the flush)
        return;
    }

    gActiveBattler = gBattlerTarget;
    if (!(gMoveResultFlags & MOVE_RESULT_MISSED))
    {
        switch (gMoveResultFlags & (u8)(~MOVE_RESULT_MISSED))
        {
        case MOVE_RESULT_SUPER_EFFECTIVE:
            BtlController_EmitPlaySE(B_COMM_TO_CONTROLLER, SE_SUPER_EFFECTIVE);
            MarkBattlerForControllerExec(gActiveBattler);
            break;
        case MOVE_RESULT_NOT_VERY_EFFECTIVE:
            BtlController_EmitPlaySE(B_COMM_TO_CONTROLLER, SE_NOT_EFFECTIVE);
            MarkBattlerForControllerExec(gActiveBattler);
            break;
        case MOVE_RESULT_DOESNT_AFFECT_FOE:
        case MOVE_RESULT_FAILED:
            // no sound
            break;
        case MOVE_RESULT_FOE_ENDURED:
        case MOVE_RESULT_ONE_HIT_KO:
        case MOVE_RESULT_FOE_HUNG_ON:
        default:
            if (gMoveResultFlags & MOVE_RESULT_SUPER_EFFECTIVE)
            {
                BtlController_EmitPlaySE(B_COMM_TO_CONTROLLER, SE_SUPER_EFFECTIVE);
                MarkBattlerForControllerExec(gActiveBattler);
            }
            else if (gMoveResultFlags & MOVE_RESULT_NOT_VERY_EFFECTIVE)
            {
                BtlController_EmitPlaySE(B_COMM_TO_CONTROLLER, SE_NOT_EFFECTIVE);
                MarkBattlerForControllerExec(gActiveBattler);
            }
            else if (!(gMoveResultFlags & (MOVE_RESULT_DOESNT_AFFECT_FOE | MOVE_RESULT_FAILED)))
            {
                BtlController_EmitPlaySE(B_COMM_TO_CONTROLLER, SE_EFFECTIVE);
                MarkBattlerForControllerExec(gActiveBattler);
            }
            break;
        }
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_resultmessage(void)
{
    u32 stringId = 0;

    if (gBattleControllerExecFlags)
        return;
    if (MpSpreadHolds(gBattlerTarget) && (sMpSpread.recMask & gBitTable[gBattlerTarget]))
    {
        gBattlescriptCurrInstr++;   // (said after every HP bar has gone down)
        return;
    }

    if (gMoveResultFlags & MOVE_RESULT_MISSED && (!(gMoveResultFlags & MOVE_RESULT_DOESNT_AFFECT_FOE) || gBattleCommunication[MISS_TYPE] > B_MSG_AVOIDED_ATK))
    {
        stringId = gMissStringIds[gBattleCommunication[MISS_TYPE]];
        gBattleCommunication[MSG_DISPLAY] = 1;
    }
    else
    {
        gBattleCommunication[MSG_DISPLAY] = 1;
        switch (gMoveResultFlags & (u8)(~MOVE_RESULT_MISSED))
        {
        case MOVE_RESULT_SUPER_EFFECTIVE:
            stringId = STRINGID_SUPEREFFECTIVE;
            break;
        case MOVE_RESULT_NOT_VERY_EFFECTIVE:
            stringId = STRINGID_NOTVERYEFFECTIVE;
            break;
        case MOVE_RESULT_ONE_HIT_KO:
            stringId = STRINGID_ONEHITKO;
            break;
        case MOVE_RESULT_FOE_ENDURED:
            stringId = STRINGID_PKMNENDUREDHIT;
            break;
        case MOVE_RESULT_FAILED:
            stringId = STRINGID_BUTITFAILED;
            break;
        case MOVE_RESULT_DOESNT_AFFECT_FOE:
            stringId = STRINGID_ITDOESNTAFFECT;
            break;
        case MOVE_RESULT_FOE_HUNG_ON:
            gLastUsedItem = gBattleMons[gBattlerTarget].item;
            gPotentialItemEffectBattler = gBattlerTarget;
            gMoveResultFlags &= ~(MOVE_RESULT_FOE_ENDURED | MOVE_RESULT_FOE_HUNG_ON);
            BattleScriptPushCursor();
            gBattlescriptCurrInstr = BattleScript_FocusBandActivates;
            return;
        default:
            if (gMoveResultFlags & MOVE_RESULT_DOESNT_AFFECT_FOE)
            {
                stringId = STRINGID_ITDOESNTAFFECT;
            }
            else if (gMoveResultFlags & MOVE_RESULT_ONE_HIT_KO)
            {
                gMoveResultFlags &= ~MOVE_RESULT_ONE_HIT_KO;
                gMoveResultFlags &= ~MOVE_RESULT_SUPER_EFFECTIVE;
                gMoveResultFlags &= ~MOVE_RESULT_NOT_VERY_EFFECTIVE;
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_OneHitKOMsg;
                return;
            }
            else if (gMoveResultFlags & MOVE_RESULT_FOE_ENDURED)
            {
                gMoveResultFlags &= ~(MOVE_RESULT_FOE_ENDURED | MOVE_RESULT_FOE_HUNG_ON);
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_EnduredMsg;
                return;
            }
            else if (gMoveResultFlags & MOVE_RESULT_FOE_HUNG_ON)
            {
                gLastUsedItem = gBattleMons[gBattlerTarget].item;
                gPotentialItemEffectBattler = gBattlerTarget;
                gMoveResultFlags &= ~(MOVE_RESULT_FOE_ENDURED | MOVE_RESULT_FOE_HUNG_ON);
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_FocusBandActivates;
                return;
            }
            else if (gMoveResultFlags & MOVE_RESULT_FAILED)
            {
                stringId = STRINGID_BUTITFAILED;
            }
            else
            {
                gBattleCommunication[MSG_DISPLAY] = 0;
            }
        }
    }

    if (sMpSpread.flushing && sMpSpread.count > 1)   // (several hit at once: which one it was)
        stringId = stringId == STRINGID_SUPEREFFECTIVE ? STRINGID_MP_SUPER_ON
                 : stringId == STRINGID_NOTVERYEFFECTIVE ? STRINGID_MP_NOTVERY_ON : stringId;
    if (stringId)
        PrepareStringBattle(stringId, gBattlerAttacker);

    gBattlescriptCurrInstr++;
}

static void Cmd_printstring(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        u16 var = T2_READ_16(gBattlescriptCurrInstr + 1);
        PrepareStringBattle(var, gBattlerAttacker);
        gBattlescriptCurrInstr += 3;
        gBattleCommunication[MSG_DISPLAY] = 1;
    }
}

static void Cmd_printselectionstring(void)
{
    gActiveBattler = gBattlerAttacker;

    BtlController_EmitPrintSelectionString(B_COMM_TO_CONTROLLER, T2_READ_16(gBattlescriptCurrInstr + 1));
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 3;
    gBattleCommunication[MSG_DISPLAY] = 1;
}

static void Cmd_waitmessage(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        if (!gBattleCommunication[MSG_DISPLAY])
        {
            gBattlescriptCurrInstr += 3;
        }
        else
        {
            u16 toWait = T2_READ_16(gBattlescriptCurrInstr + 1);
            // Moemon Co-op: A/B moves on once the message has been up a moment
            // (not in link battles, where the other game has to see it too)
            if (!(gBattleTypeFlags & BATTLE_TYPE_LINK) && gPauseCounterBattle >= B_WAIT_TIME_MIN_BEFORE_SKIP
             && JOY_NEW(A_BUTTON | B_BUTTON))
                gPauseCounterBattle = toWait;
            if (++gPauseCounterBattle >= toWait)
            {
                gPauseCounterBattle = 0;
                gBattlescriptCurrInstr += 3;
                gBattleCommunication[MSG_DISPLAY] = 0;
            }
        }
    }
}

static void Cmd_printfromtable(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        const u16 *ptr = (const u16 *) T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        ptr += gBattleCommunication[MULTISTRING_CHOOSER];

        PrepareStringBattle(*ptr, gBattlerAttacker);

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        gBattleCommunication[MSG_DISPLAY] = 1;
    }
}

static void Cmd_printselectionstringfromtable(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        const u16 *ptr = (const u16 *) T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        ptr += gBattleCommunication[MULTISTRING_CHOOSER];

        gActiveBattler = gBattlerAttacker;
        BtlController_EmitPrintSelectionString(B_COMM_TO_CONTROLLER, *ptr);
        MarkBattlerForControllerExec(gActiveBattler);

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        gBattleCommunication[MSG_DISPLAY] = 1;
    }
}

u8 GetBattlerTurnOrderNum(u8 battler)
{
    s32 i;
    for (i = 0; i < gBattlersCount; i++)
    {
        if (gBattlerByTurnOrder[i] == battler)
            break;
    }
    return i;
}

#define INCREMENT_RESET_RETURN                  \
{                                               \
    gBattlescriptCurrInstr++;                   \
    gBattleCommunication[MOVE_EFFECT_BYTE] = 0; \
    return;                                     \
}

#define RESET_RETURN                            \
{                                               \
    gBattleCommunication[MOVE_EFFECT_BYTE] = 0; \
    return;                                     \
}

void SetMoveEffect(bool8 primary, u8 certain)
{
    bool32 statusChanged = FALSE;
    u8 affectsUser = 0; // 0x40 otherwise
    bool32 noSunCanFreeze = TRUE;

    if (gBattleCommunication[MOVE_EFFECT_BYTE] & MOVE_EFFECT_AFFECTS_USER)
    {
        gEffectBattler = gBattlerAttacker; // battler that effects get applied on
        gBattleCommunication[MOVE_EFFECT_BYTE] &= ~MOVE_EFFECT_AFFECTS_USER;
        affectsUser = MOVE_EFFECT_AFFECTS_USER;
        gBattleScripting.battler = gBattlerTarget; // theoretically the attacker
    }
    else
    {
        gEffectBattler = gBattlerTarget;
        gBattleScripting.battler = gBattlerAttacker;
    }

    if (gBattleMons[gEffectBattler].ability == ABILITY_SHIELD_DUST && !(gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
        && !primary && gBattleCommunication[MOVE_EFFECT_BYTE] <= 9)
        INCREMENT_RESET_RETURN

    if (gSideStatuses[GET_BATTLER_SIDE(gEffectBattler)] & SIDE_STATUS_SAFEGUARD && !(gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
        && !primary && gBattleCommunication[MOVE_EFFECT_BYTE] <= 7)
        INCREMENT_RESET_RETURN

    // Moemon Kai: LEAF GUARD keeps every status off in sunshine
    if (MP_Gen4_TargetAbility(gBattlerAttacker, gEffectBattler) == ABILITY_LEAF_GUARD && WEATHER_HAS_EFFECT2
        && (gBattleWeather & B_WEATHER_SUN) && gBattleCommunication[MOVE_EFFECT_BYTE] >= MOVE_EFFECT_SLEEP
        && gBattleCommunication[MOVE_EFFECT_BYTE] <= MOVE_EFFECT_TOXIC && affectsUser != MOVE_EFFECT_AFFECTS_USER)
        INCREMENT_RESET_RETURN

    // Moemon Kai: Gen 5-9 status protection (MISTY / ELECTRIC TERRAIN, COMATOSE, PURIFYING SALT, the VEILs...)
    if (affectsUser != MOVE_EFFECT_AFFECTS_USER && MP_Gen59_StatusBlocked(gEffectBattler, gBattleCommunication[MOVE_EFFECT_BYTE]))
        INCREMENT_RESET_RETURN

    if (gBattleMons[gEffectBattler].hp == 0
        && gBattleCommunication[MOVE_EFFECT_BYTE] != MOVE_EFFECT_PAYDAY
        && gBattleCommunication[MOVE_EFFECT_BYTE] != MOVE_EFFECT_STEAL_ITEM)
        INCREMENT_RESET_RETURN

    if (gBattleMons[gEffectBattler].status2 & STATUS2_SUBSTITUTE && affectsUser != MOVE_EFFECT_AFFECTS_USER)
        INCREMENT_RESET_RETURN

    // Moemon Kai: POKéMON STADIUM's SLEEP and FREEZE CLAUSES: one of a side's POKéMON asleep / frozen at a time
    if (affectsUser != MOVE_EFFECT_AFFECTS_USER && MP_StadiumClause_Blocks(gEffectBattler, gBattleCommunication[MOVE_EFFECT_BYTE]))
    {
        if (primary)
        {
            gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
            gBattlescriptCurrInstr = BattleScript_ButItFailed;
            return;
        }
        INCREMENT_RESET_RETURN
    }

    if (gBattleCommunication[MOVE_EFFECT_BYTE] <= PRIMARY_STATUS_MOVE_EFFECT)
    {
        switch (sStatusFlagsForMoveEffects[gBattleCommunication[MOVE_EFFECT_BYTE]])
        {
        case STATUS1_SLEEP:
            // check active uproar
            if (gBattleMons[gEffectBattler].ability != ABILITY_SOUNDPROOF)
            {
                for (gActiveBattler = 0;
                    gActiveBattler < gBattlersCount && !(gBattleMons[gActiveBattler].status2 & STATUS2_UPROAR);
                    gActiveBattler++)
                {}
            }
            else
            {
                gActiveBattler = gBattlersCount;
            }

            if (gBattleMons[gEffectBattler].status1)
                break;
            if (gActiveBattler != gBattlersCount)
                break;
            if (gBattleMons[gEffectBattler].ability == ABILITY_VITAL_SPIRIT)
                break;
            if (gBattleMons[gEffectBattler].ability == ABILITY_INSOMNIA)
                break;

            CancelMultiTurnMoves(gEffectBattler);
            statusChanged = TRUE;
            break;
        case STATUS1_POISON:
            if (gBattleMons[gEffectBattler].ability == ABILITY_IMMUNITY
                && (primary == TRUE || certain == MOVE_EFFECT_CERTAIN))
            {
                gLastUsedAbility = ABILITY_IMMUNITY;
                RecordAbilityBattle(gEffectBattler, ABILITY_IMMUNITY);

                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_PSNPrevention;

                if (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
                {
                    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_ABILITY_STATUS;
                    gHitMarker &= ~HITMARKER_STATUS_ABILITY_EFFECT;
                }
                else
                {
                    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_MOVE_STATUS;
                }
                RESET_RETURN
            }
            if (((IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_POISON) && !CORRODES) || (IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_STEEL) && !CORRODES))
                && (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
                && (primary == TRUE || certain == MOVE_EFFECT_CERTAIN))
            {
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_PSNPrevention;

                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STATUS_HAD_NO_EFFECT;
                RESET_RETURN
            }
            if ((IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_POISON) && !CORRODES))
                break;
            if ((IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_STEEL) && !CORRODES))
                break;
            if (gBattleMons[gEffectBattler].status1)
                break;
            if (gBattleMons[gEffectBattler].ability == ABILITY_IMMUNITY)
                break;

            statusChanged = TRUE;
            break;
        case STATUS1_BURN:
            if (gBattleMons[gEffectBattler].ability == ABILITY_WATER_VEIL
                && (primary == TRUE || certain == MOVE_EFFECT_CERTAIN))
            {
                gLastUsedAbility = ABILITY_WATER_VEIL;
                RecordAbilityBattle(gEffectBattler, ABILITY_WATER_VEIL);

                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_BRNPrevention;
                if (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
                {
                    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_ABILITY_STATUS;
                    gHitMarker &= ~HITMARKER_STATUS_ABILITY_EFFECT;
                }
                else
                {
                    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_MOVE_STATUS;
                }
                RESET_RETURN
            }
            if (IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_FIRE)
                && (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
                && (primary == TRUE || certain == MOVE_EFFECT_CERTAIN))
            {
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_BRNPrevention;

                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STATUS_HAD_NO_EFFECT;
                RESET_RETURN
            }
            if (IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_FIRE))
                break;
            if (gBattleMons[gEffectBattler].ability == ABILITY_WATER_VEIL)
                break;
            if (gBattleMons[gEffectBattler].status1)
                break;

            statusChanged = TRUE;
            break;
        case STATUS1_FREEZE:
            if (WEATHER_HAS_EFFECT && gBattleWeather & B_WEATHER_SUN)
                noSunCanFreeze = FALSE;
            if (IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_ICE))
                break;
            if (gBattleMons[gEffectBattler].status1)
                break;
            if (noSunCanFreeze == FALSE)
                break;
            if (gBattleMons[gEffectBattler].ability == ABILITY_MAGMA_ARMOR)
                break;

            CancelMultiTurnMoves(gEffectBattler);
            statusChanged = TRUE;
            break;
        case STATUS1_PARALYSIS:
            if (gBattleMons[gEffectBattler].ability == ABILITY_LIMBER)
            {
                if (primary == TRUE || certain == MOVE_EFFECT_CERTAIN)
                {
                    gLastUsedAbility = ABILITY_LIMBER;
                    RecordAbilityBattle(gEffectBattler, ABILITY_LIMBER);

                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = BattleScript_PRLZPrevention;

                    if (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
                    {
                        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_ABILITY_STATUS;
                        gHitMarker &= ~HITMARKER_STATUS_ABILITY_EFFECT;
                    }
                    else
                    {
                        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_MOVE_STATUS;
                    }
                    RESET_RETURN
                }
                else
                {
                    break;
                }
            }
            if (gBattleMons[gEffectBattler].status1)
                break;

            statusChanged = TRUE;
            break;
        case STATUS1_TOXIC_POISON:
            if (gBattleMons[gEffectBattler].ability == ABILITY_IMMUNITY && (primary == TRUE || certain == MOVE_EFFECT_CERTAIN))
            {
                gLastUsedAbility = ABILITY_IMMUNITY;
                RecordAbilityBattle(gEffectBattler, ABILITY_IMMUNITY);

                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_PSNPrevention;

                if (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
                {
                    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_ABILITY_STATUS;
                    gHitMarker &= ~HITMARKER_STATUS_ABILITY_EFFECT;
                }
                else
                {
                    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ABILITY_PREVENTS_MOVE_STATUS;
                }
                RESET_RETURN
            }
            if (((IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_POISON) && !CORRODES) || (IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_STEEL) && !CORRODES))
                && (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
                && (primary == TRUE || certain == MOVE_EFFECT_CERTAIN))
            {
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_PSNPrevention;

                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STATUS_HAD_NO_EFFECT;
                RESET_RETURN
            }
            if (gBattleMons[gEffectBattler].status1)
                break;
            if (!(IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_POISON) && !CORRODES) && !(IS_BATTLER_OF_TYPE(gEffectBattler, TYPE_STEEL) && !CORRODES))
            {
                if (gBattleMons[gEffectBattler].ability == ABILITY_IMMUNITY)
                    break;

                // It's redundant, because at this point we know the status1 value is 0.
                gBattleMons[gEffectBattler].status1 &= ~STATUS1_TOXIC_POISON;
                gBattleMons[gEffectBattler].status1 &= ~STATUS1_POISON;
                statusChanged = TRUE;
                break;
            }
            else
            {
                gMoveResultFlags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
            }
            break;
        }
        if (statusChanged == TRUE)
        {
            BattleScriptPush(gBattlescriptCurrInstr + 1);

            if (sStatusFlagsForMoveEffects[gBattleCommunication[MOVE_EFFECT_BYTE]] == STATUS1_SLEEP)
                gBattleMons[gEffectBattler].status1 |= STATUS1_SLEEP_TURN((Random() & 3) + 2); // 2-5 turns
            else
                gBattleMons[gEffectBattler].status1 |= sStatusFlagsForMoveEffects[gBattleCommunication[MOVE_EFFECT_BYTE]];

            gBattlescriptCurrInstr = sMoveEffectBS_Ptrs[gBattleCommunication[MOVE_EFFECT_BYTE]];

            gActiveBattler = gEffectBattler;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, sizeof(gBattleMons[gEffectBattler].status1), &gBattleMons[gEffectBattler].status1);
            MarkBattlerForControllerExec(gActiveBattler);

            if (gHitMarker & HITMARKER_STATUS_ABILITY_EFFECT)
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STATUSED_BY_ABILITY;
                gHitMarker &= ~HITMARKER_STATUS_ABILITY_EFFECT;
            }
            else
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STATUSED;
            }

            // for synchronize

            if (gBattleCommunication[MOVE_EFFECT_BYTE] == MOVE_EFFECT_POISON
             || gBattleCommunication[MOVE_EFFECT_BYTE] == MOVE_EFFECT_TOXIC
             || gBattleCommunication[MOVE_EFFECT_BYTE] == MOVE_EFFECT_PARALYSIS
             || gBattleCommunication[MOVE_EFFECT_BYTE] == MOVE_EFFECT_BURN)
             {
                u8 *synchronizeEffect = &gBattleStruct->synchronizeMoveEffect;
                *synchronizeEffect = gBattleCommunication[MOVE_EFFECT_BYTE];
                gHitMarker |= HITMARKER_SYNCHRONIZE_EFFECT;
             }
            return;
        }
        else if (statusChanged == FALSE)
        {
            gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
            gBattlescriptCurrInstr++;
            return;
        }
        return;
    }
    else
    {
        if (gBattleMons[gEffectBattler].status2 & sStatusFlagsForMoveEffects[gBattleCommunication[MOVE_EFFECT_BYTE]])
        {
            gBattlescriptCurrInstr++;
        }
        else
        {
            u8 side;
            switch (gBattleCommunication[MOVE_EFFECT_BYTE])
            {
            case MOVE_EFFECT_CONFUSION:
                if (gBattleMons[gEffectBattler].ability == ABILITY_OWN_TEMPO
                    || gBattleMons[gEffectBattler].status2 & STATUS2_CONFUSION)
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleMons[gEffectBattler].status2 |= STATUS2_CONFUSION_TURN(((Random()) % 4) + 2); // 2-5 turns

                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = sMoveEffectBS_Ptrs[gBattleCommunication[MOVE_EFFECT_BYTE]];
                }
                break;
            case MOVE_EFFECT_FLINCH:
                if (gBattleMons[gEffectBattler].ability == ABILITY_INNER_FOCUS)
                {
                    if (primary == TRUE || certain == MOVE_EFFECT_CERTAIN)
                    {
                        gLastUsedAbility = ABILITY_INNER_FOCUS;
                        RecordAbilityBattle(gEffectBattler, ABILITY_INNER_FOCUS);
                        gBattlescriptCurrInstr = BattleScript_FlinchPrevention;
                    }
                    else
                    {
                        gBattlescriptCurrInstr++;
                    }
                }
                else
                {
                    if (GetBattlerTurnOrderNum(gEffectBattler) > gCurrentTurnActionNumber)
                        gBattleMons[gEffectBattler].status2 |= sStatusFlagsForMoveEffects[gBattleCommunication[MOVE_EFFECT_BYTE]];
                    gBattlescriptCurrInstr++;
                }
                break;
            case MOVE_EFFECT_UPROAR:
                if (!(gBattleMons[gEffectBattler].status2 & STATUS2_UPROAR))
                {
                    gBattleMons[gEffectBattler].status2 |= STATUS2_MULTIPLETURNS;
                    gLockedMoves[gEffectBattler] = gCurrentMove;
                    gBattleMons[gEffectBattler].status2 |= STATUS2_UPROAR_TURN((Random() & 3) + 2); // 2-5 turns

                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = sMoveEffectBS_Ptrs[gBattleCommunication[MOVE_EFFECT_BYTE]];
                }
                else
                {
                    gBattlescriptCurrInstr++;
                }
                break;
            case MOVE_EFFECT_PAYDAY:
                if (GET_BATTLER_SIDE(gBattlerAttacker) == B_SIDE_PLAYER)
                {
                    u16 payday = gPaydayMoney;
                    gPaydayMoney += (gBattleMons[gBattlerAttacker].level * 5);
                    if (payday > gPaydayMoney)
                        gPaydayMoney = 0xFFFF;
                }
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = sMoveEffectBS_Ptrs[gBattleCommunication[MOVE_EFFECT_BYTE]];
                break;
            case MOVE_EFFECT_TRI_ATTACK:
                if (gBattleMons[gEffectBattler].status1)
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleCommunication[MOVE_EFFECT_BYTE] = Random() % 3 + 3;
                    SetMoveEffect(FALSE, 0);
                }
                break;
            case MOVE_EFFECT_CHARGING:
                gBattleMons[gEffectBattler].status2 |= STATUS2_MULTIPLETURNS;
                gLockedMoves[gEffectBattler] = gCurrentMove;
                gProtectStructs[gEffectBattler].chargingTurn = 1;
                gBattlescriptCurrInstr++;
                break;
            case MOVE_EFFECT_WRAP:
                if (gBattleMons[gEffectBattler].status2 & STATUS2_WRAPPED)
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleMons[gEffectBattler].status2 |= STATUS2_WRAPPED_TURN((Random() & 3) + 3); // 3-6 turns

                    *(gBattleStruct->wrappedMove + gEffectBattler * 2 + 0) = gCurrentMove;
                    *(gBattleStruct->wrappedMove + gEffectBattler * 2 + 1) = gCurrentMove >> 8;
                    *(gBattleStruct->wrappedBy + gEffectBattler) = gBattlerAttacker;

                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = sMoveEffectBS_Ptrs[gBattleCommunication[MOVE_EFFECT_BYTE]];

                    for (gBattleCommunication[MULTISTRING_CHOOSER] = 0; ; gBattleCommunication[MULTISTRING_CHOOSER]++)
                    {
                        if (gBattleCommunication[MULTISTRING_CHOOSER] >= NUM_TRAPPING_MOVES - 1)
                            break;
                        if (gTrappingMoves[gBattleCommunication[MULTISTRING_CHOOSER]] == gCurrentMove)
                            break;
                    }
                }
                break;
            case MOVE_EFFECT_RECOIL_25: // 25% recoil
                gBattleMoveDamage = (gHpDealt) / 4;
                if (gBattleMoveDamage == 0)
                    gBattleMoveDamage = 1;

                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = sMoveEffectBS_Ptrs[gBattleCommunication[MOVE_EFFECT_BYTE]];
                break;
            case MOVE_EFFECT_ATK_PLUS_1:
            case MOVE_EFFECT_DEF_PLUS_1:
            case MOVE_EFFECT_SPD_PLUS_1:
            case MOVE_EFFECT_SP_ATK_PLUS_1:
            case MOVE_EFFECT_SP_DEF_PLUS_1:
            case MOVE_EFFECT_ACC_PLUS_1:
            case MOVE_EFFECT_EVS_PLUS_1:
                if (ChangeStatBuffs(SET_STAT_BUFF_VALUE(1),
                                    gBattleCommunication[MOVE_EFFECT_BYTE] - MOVE_EFFECT_ATK_PLUS_1 + 1,
                                    affectsUser, 0))
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleScripting.animArg1 = gBattleCommunication[MOVE_EFFECT_BYTE] & ~(MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_CERTAIN);
                    gBattleScripting.animArg2 = 0;
                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = BattleScript_StatUp;
                }
                break;
            case MOVE_EFFECT_ATK_MINUS_1:
            case MOVE_EFFECT_DEF_MINUS_1:
            case MOVE_EFFECT_SPD_MINUS_1:
            case MOVE_EFFECT_SP_ATK_MINUS_1:
            case MOVE_EFFECT_SP_DEF_MINUS_1:
            case MOVE_EFFECT_ACC_MINUS_1:
            case MOVE_EFFECT_EVS_MINUS_1:
                if (ChangeStatBuffs(SET_STAT_BUFF_VALUE(1) | STAT_BUFF_NEGATIVE,
                                    gBattleCommunication[MOVE_EFFECT_BYTE] - MOVE_EFFECT_ATK_MINUS_1 + 1,
                                    affectsUser, 0))
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleScripting.animArg1 = gBattleCommunication[MOVE_EFFECT_BYTE] & ~(MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_CERTAIN);
                    gBattleScripting.animArg2 = 0;
                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = BattleScript_StatDown;
                }
                break;
            case MOVE_EFFECT_ATK_PLUS_2:
            case MOVE_EFFECT_DEF_PLUS_2:
            case MOVE_EFFECT_SPD_PLUS_2:
            case MOVE_EFFECT_SP_ATK_PLUS_2:
            case MOVE_EFFECT_SP_DEF_PLUS_2:
            case MOVE_EFFECT_ACC_PLUS_2:
            case MOVE_EFFECT_EVS_PLUS_2:
                if (ChangeStatBuffs(SET_STAT_BUFF_VALUE(2),
                                    gBattleCommunication[MOVE_EFFECT_BYTE] - MOVE_EFFECT_ATK_PLUS_2 + 1,
                                    affectsUser, 0))
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleScripting.animArg1 = gBattleCommunication[MOVE_EFFECT_BYTE] & ~(MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_CERTAIN);
                    gBattleScripting.animArg2 = 0;
                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = BattleScript_StatUp;
                }
                break;
            case MOVE_EFFECT_ATK_MINUS_2:
            case MOVE_EFFECT_DEF_MINUS_2:
            case MOVE_EFFECT_SPD_MINUS_2:
            case MOVE_EFFECT_SP_ATK_MINUS_2:
            case MOVE_EFFECT_SP_DEF_MINUS_2:
            case MOVE_EFFECT_ACC_MINUS_2:
            case MOVE_EFFECT_EVS_MINUS_2:
                if (ChangeStatBuffs(SET_STAT_BUFF_VALUE(2) | STAT_BUFF_NEGATIVE,
                                    gBattleCommunication[MOVE_EFFECT_BYTE] - MOVE_EFFECT_ATK_MINUS_2 + 1,
                                    affectsUser, 0))
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleScripting.animArg1 = gBattleCommunication[MOVE_EFFECT_BYTE] & ~(MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_CERTAIN);
                    gBattleScripting.animArg2 = 0;
                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = BattleScript_StatDown;
                }
                break;
            case MOVE_EFFECT_RECHARGE:
                gBattleMons[gEffectBattler].status2 |= STATUS2_RECHARGE;
                gDisableStructs[gEffectBattler].rechargeTimer = 2;
                gLockedMoves[gEffectBattler] = gCurrentMove;
                gBattlescriptCurrInstr++;
                break;
            case MOVE_EFFECT_RAGE:
                gBattleMons[gBattlerAttacker].status2 |= STATUS2_RAGE;
                gBattlescriptCurrInstr++;
                break;
            case MOVE_EFFECT_STEAL_ITEM:
                {
                    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER_HILL)
                    {
                        gBattlescriptCurrInstr++;
                        break;
                    }

                    side = GetBattlerSide(gBattlerAttacker);
                    if (GetBattlerSide(gBattlerAttacker) == B_SIDE_OPPONENT
                        && !(gBattleTypeFlags &
                            (BATTLE_TYPE_EREADER_TRAINER
                            | BATTLE_TYPE_FRONTIER
                            | BATTLE_TYPE_LINK
                            | BATTLE_TYPE_RECORDED_LINK
                            | BATTLE_TYPE_SECRET_BASE)))
                    {
                        gBattlescriptCurrInstr++;
                    }
                    else if (!(gBattleTypeFlags &
                            (BATTLE_TYPE_EREADER_TRAINER
                            | BATTLE_TYPE_FRONTIER
                            | BATTLE_TYPE_LINK
                            | BATTLE_TYPE_RECORDED_LINK
                            | BATTLE_TYPE_SECRET_BASE))
                        && (gWishFutureKnock.knockedOffMons[side] & gBitTable[gBattlerPartyIndexes[gBattlerAttacker]]))
                    {
                        gBattlescriptCurrInstr++;
                    }
                    else if (gBattleMons[gBattlerTarget].item
                        && gBattleMons[gBattlerTarget].ability == ABILITY_STICKY_HOLD)
                    {
                        BattleScriptPushCursor();
                        gBattlescriptCurrInstr = BattleScript_NoItemSteal;

                        gLastUsedAbility = gBattleMons[gBattlerTarget].ability;
                        RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
                    }
                    else if (gBattleMons[gBattlerAttacker].item != ITEM_NONE
                        || gBattleMons[gBattlerTarget].item == ITEM_ENIGMA_BERRY
                        || IS_ITEM_MAIL(gBattleMons[gBattlerTarget].item)
                        || MP_IS_ITEM_HM(gBattleMons[gBattlerTarget].item)   // Moemon Kai: a held HM stays put
                        || gBattleMons[gBattlerTarget].item == ITEM_NONE)
                    {
                        gBattlescriptCurrInstr++;
                    }
                    else
                    {
                        u16 *changedItem = &gBattleStruct->changedItems[gBattlerAttacker];
                        gLastUsedItem = *changedItem = gBattleMons[gBattlerTarget].item;
                        gBattleMons[gBattlerTarget].item = ITEM_NONE;

                        gActiveBattler = gBattlerAttacker;
                        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HELDITEM_BATTLE, 0, sizeof(gLastUsedItem), &gLastUsedItem);
                        MarkBattlerForControllerExec(gBattlerAttacker);

                        gActiveBattler = gBattlerTarget;
                        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HELDITEM_BATTLE, 0, sizeof(gBattleMons[gBattlerTarget].item), &gBattleMons[gBattlerTarget].item);
                        MarkBattlerForControllerExec(gBattlerTarget);

                        BattleScriptPush(gBattlescriptCurrInstr + 1);
                        gBattlescriptCurrInstr = BattleScript_ItemSteal;

                        *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gBattlerTarget]) + 0) = 0;
                        *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gBattlerTarget]) + 1) = 0;
                    }
                }
                break;
            case MOVE_EFFECT_PREVENT_ESCAPE:
                gBattleMons[gBattlerTarget].status2 |= STATUS2_ESCAPE_PREVENTION;
                gDisableStructs[gBattlerTarget].battlerPreventingEscape = gBattlerAttacker;
                gBattlescriptCurrInstr++;
                break;
            case MOVE_EFFECT_NIGHTMARE:
                gBattleMons[gBattlerTarget].status2 |= STATUS2_NIGHTMARE;
                gBattlescriptCurrInstr++;
                break;
            case MOVE_EFFECT_ALL_STATS_UP:
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_AllStatsUp;
                break;
            case MOVE_EFFECT_RAPIDSPIN:
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_RapidSpinAway;
                break;
            case MOVE_EFFECT_REMOVE_PARALYSIS: // Smelling salts
                if (!(gBattleMons[gBattlerTarget].status1 & STATUS1_PARALYSIS))
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleMons[gBattlerTarget].status1 &= ~STATUS1_PARALYSIS;

                    gActiveBattler = gBattlerTarget;
                    BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].status1), &gBattleMons[gActiveBattler].status1);
                    MarkBattlerForControllerExec(gActiveBattler);

                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = BattleScript_TargetPRLZHeal;
                }
                break;
            case MOVE_EFFECT_ATK_DEF_DOWN: // SuperPower
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_AtkDefDown;
                break;
            case MOVE_EFFECT_DEF_SPDEF_DOWN: // Moemon Kai: CLOSE COMBAT
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_G4DefSpDefDown;
                break;
            case MOVE_EFFECT_RECOIL_50: // Moemon Kai: HEAD SMASH
                gBattleMoveDamage = gHpDealt / 2;
                if (gBattleMoveDamage == 0)
                    gBattleMoveDamage = 1;
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_MoveEffectRecoil;
                break;
            case MOVE_EFFECT_RECOIL_33: // Double Edge
                gBattleMoveDamage = gHpDealt / 3;
                if (gBattleMoveDamage == 0)
                    gBattleMoveDamage = 1;

                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = sMoveEffectBS_Ptrs[gBattleCommunication[MOVE_EFFECT_BYTE]];
                break;
            case MOVE_EFFECT_THRASH:
                if (gBattleMons[gEffectBattler].status2 & STATUS2_LOCK_CONFUSE)
                {
                    gBattlescriptCurrInstr++;
                }
                else
                {
                    gBattleMons[gEffectBattler].status2 |= STATUS2_MULTIPLETURNS;
                    gLockedMoves[gEffectBattler] = gCurrentMove;
                    gBattleMons[gEffectBattler].status2 |= STATUS2_LOCK_CONFUSE_TURN((Random() & 1) + 2); // thrash for 2-3 turns
                }
                break;
            case MOVE_EFFECT_KNOCK_OFF:
                if (gBattleMons[gEffectBattler].ability == ABILITY_STICKY_HOLD)
                {
                    if (gBattleMons[gEffectBattler].item == ITEM_NONE)
                    {
                        gBattlescriptCurrInstr++;
                    }
                    else
                    {
                        gLastUsedAbility = ABILITY_STICKY_HOLD;
                        gBattlescriptCurrInstr = BattleScript_StickyHoldActivates;
                        RecordAbilityBattle(gEffectBattler, ABILITY_STICKY_HOLD);
                    }
                    break;
                }
                if (gBattleMons[gEffectBattler].item)
                {
                    side = GetBattlerSide(gEffectBattler);

                    gLastUsedItem = gBattleMons[gEffectBattler].item;
                    gBattleMons[gEffectBattler].item = ITEM_NONE;
                    gWishFutureKnock.knockedOffMons[side] |= gBitTable[gBattlerPartyIndexes[gEffectBattler]];

                    BattleScriptPush(gBattlescriptCurrInstr + 1);
                    gBattlescriptCurrInstr = BattleScript_KnockedOff;

                    *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gEffectBattler]) + 0) = 0;
                    *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gEffectBattler]) + 1) = 0;
                }
                else
                {
                    gBattlescriptCurrInstr++;
                }
                break;
            case MOVE_EFFECT_SP_ATK_TWO_DOWN: // Overheat
                BattleScriptPush(gBattlescriptCurrInstr + 1);
                gBattlescriptCurrInstr = BattleScript_SAtkDown2;
                break;
            }
        }
    }

    gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
}

static void Cmd_seteffectwithchance(void)
{
    u32 percentChance;

    if (gBattleMons[gBattlerAttacker].ability == ABILITY_SERENE_GRACE)
        percentChance = gBattleMoves[gCurrentMove].secondaryEffectChance * 2;
    else
        percentChance = gBattleMoves[gCurrentMove].secondaryEffectChance;

    // Moemon Co-op: a spread move's added effect is decided now, done after every HP bar (the flush)
    if (sMpSpread.flushing && gBattlerTarget < MAX_BATTLERS_COUNT && (sMpSpread.recMask & gBitTable[gBattlerTarget]))
    {
        if ((sMpSpread.effMask & gBitTable[gBattlerTarget]) && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
        {
            gBattleCommunication[MOVE_EFFECT_BYTE] = sMpSpread.effect[gBattlerTarget];
            SetMoveEffect(FALSE, (sMpSpread.effCertain & gBitTable[gBattlerTarget]) ? MOVE_EFFECT_CERTAIN : 0);
        }
        else
            gBattlescriptCurrInstr++;
        return;
    }
    if (MpSpreadHolds(gBattlerTarget) && (sMpSpread.recMask & gBitTable[gBattlerTarget]))
    {
        u8 b = gBattlerTarget, eff = gBattleCommunication[MOVE_EFFECT_BYTE];
        bool8 happens = FALSE, certain = FALSE;
        if ((eff & MOVE_EFFECT_CERTAIN) && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
            happens = certain = TRUE, eff &= ~MOVE_EFFECT_CERTAIN;
        else if (gCurrentMove == MOVE_CHATTER)
        {
            bool8 MP_Chatter_Confuses(u8 attacker, u8 target, u16 random);
            happens = MP_Chatter_Confuses(gBattlerAttacker, b, Random()) && eff && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT);
        }
        else if (Random() % 100 < percentChance && eff && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
            happens = TRUE, certain = percentChance >= 100;
        if (happens)
        {
            sMpSpread.effMask |= gBitTable[b];
            sMpSpread.effect[b] = eff;
            if (certain)
                sMpSpread.effCertain |= gBitTable[b];
        }
        gBattlescriptCurrInstr++;
        return;
    }

    if (gBattleCommunication[MOVE_EFFECT_BYTE] & MOVE_EFFECT_CERTAIN
        && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
    {
        gBattleCommunication[MOVE_EFFECT_BYTE] &= ~MOVE_EFFECT_CERTAIN;
        SetMoveEffect(FALSE, MOVE_EFFECT_CERTAIN);
    }
    else if (gCurrentMove == MOVE_CHATTER)
    {
        // Moemon Kai: CHATTER confuses by CHATOT's saying, as Platinum (1%, 11% or 31%; mp_chatter.c)
        bool8 MP_Chatter_Confuses(u8 attacker, u8 target, u16 random);
        if (MP_Chatter_Confuses(gBattlerAttacker, gBattlerTarget, Random())
         && gBattleCommunication[MOVE_EFFECT_BYTE] && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
            SetMoveEffect(FALSE, 0);
        else
            gBattlescriptCurrInstr++;
    }
    else if (Random() % 100 < percentChance
             && gBattleCommunication[MOVE_EFFECT_BYTE]
             && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
    {
        if (percentChance >= 100)
            SetMoveEffect(FALSE, MOVE_EFFECT_CERTAIN);
        else
            SetMoveEffect(FALSE, 0);
    }
    else
    {
        gBattlescriptCurrInstr++;
    }

    gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
    gBattleScripting.multihitMoveEffect = 0;
}

static void Cmd_seteffectprimary(void)
{
    SetMoveEffect(TRUE, 0);
}

static void Cmd_seteffectsecondary(void)
{
    SetMoveEffect(FALSE, 0);
}

static void Cmd_clearstatusfromeffect(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    if (gBattleCommunication[MOVE_EFFECT_BYTE] <= PRIMARY_STATUS_MOVE_EFFECT)
        gBattleMons[gActiveBattler].status1 &= (~sStatusFlagsForMoveEffects[gBattleCommunication[MOVE_EFFECT_BYTE]]);
    else
        gBattleMons[gActiveBattler].status2 &= (~sStatusFlagsForMoveEffects[gBattleCommunication[MOVE_EFFECT_BYTE]]);

    gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
    gBattlescriptCurrInstr += 2;
    gBattleScripting.multihitMoveEffect = 0;
}

static void Cmd_tryfaintmon(void)
{
    const u8 *BS_ptr;

    if (gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] != 0)
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
        if (gBattlerFaintMarks & gBitTable[gActiveBattler])
        {
            BS_ptr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT);

            BattleScriptPop();
            gBattlescriptCurrInstr = BS_ptr;
            gSideStatuses[GetBattlerSide(gActiveBattler)] &= ~SIDE_STATUS_SPIKES_DAMAGED;
            MP_Gen4_ArrivalDone(gActiveBattler);   // Moemon Kai
        }
        else
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + 1;
        }
    }
    else
    {
        u8 battler;

        if (gBattlescriptCurrInstr[DSIZE8BIT] != BS_ATTACKER && MpSpreadHolds(gBattlerTarget)
            && (sMpSpread.recMask & gBitTable[gBattlerTarget]))
        {
            // Moemon Co-op: a spread move's targets faint together, after every HP bar (the flush)
            if (!(gAbsentBattlerFlags & gBitTable[gBattlerTarget]) && gBattleMons[gBattlerTarget].hp == 0)
                sMpSpread.faintMask |= gBitTable[gBattlerTarget];
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
            return;
        }
        if (gBattlescriptCurrInstr[DSIZE8BIT] == BS_ATTACKER)
        {
            gActiveBattler = gBattlerAttacker;
            battler = gBattlerTarget;
            BS_ptr = BattleScript_FaintAttacker;
        }
        else
        {
            gActiveBattler = gBattlerTarget;
            battler = gBattlerAttacker;
            BS_ptr = BattleScript_FaintTarget;
        }
        if (!(gAbsentBattlerFlags & gBitTable[gActiveBattler])
         && gBattleMons[gActiveBattler].hp == 0)
        {
            gBattlerFaintMarks |= gBitTable[gActiveBattler];
            BattleScriptPush(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR);
            gBattlescriptCurrInstr = BS_ptr;
            if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
            {
                gHitMarker |= HITMARKER_PLAYER_FAINTED;
                MP_NoteFaint(gBattleMons[gActiveBattler].personality);   // Moemon Co-op: REVIVE's cursor
                if (gBattleResults.playerFaintCounter < 255)
                    gBattleResults.playerFaintCounter++;
                AdjustFriendshipOnBattleFaint(gActiveBattler);
            }
            else
            {
                if (gBattleResults.opponentFaintCounter < 255)
                    gBattleResults.opponentFaintCounter++;
                MP_Candy_OnFoeFaint(gBattleMons[gActiveBattler].species);   // Moemon Kai: battle facilities' candies (mp_candy.c)
                {
                    void Sinnoh_RankingsDefeated(void);
                    Sinnoh_RankingsDefeated();   // Moemon Kai: POKéMON defeated (JUBILIFE TV's rankings: s3d_rankings.c)
                }
                gBattleResults.lastOpponentSpecies = GetMonData(&gEnemyParty[gBattlerPartyIndexes[gActiveBattler]], MON_DATA_SPECIES, NULL);
            }
            if ((gHitMarker & HITMARKER_DESTINYBOND) && gBattleMons[gBattlerAttacker].hp != 0)
            {
                gHitMarker &= ~HITMARKER_DESTINYBOND;
                BattleScriptPush(gBattlescriptCurrInstr);
                gBattleMoveDamage = gBattleMons[battler].hp;
                gBattlescriptCurrInstr = BattleScript_DestinyBondTakesLife;
            }
            if ((gStatuses3[gBattlerTarget] & STATUS3_GRUDGE)
             && !(gHitMarker & HITMARKER_GRUDGE)
             && GetBattlerSide(gBattlerAttacker) != GetBattlerSide(gBattlerTarget)
             && gBattleMons[gBattlerAttacker].hp != 0
             && gCurrentMove != MOVE_STRUGGLE)
            {
                u8 moveIndex = *(gBattleStruct->chosenMovePositions + gBattlerAttacker);

                gBattleMons[gBattlerAttacker].pp[moveIndex] = 0;
                BattleScriptPush(gBattlescriptCurrInstr);
                gBattlescriptCurrInstr = BattleScript_GrudgeTakesPP;
                gActiveBattler = gBattlerAttacker;
                BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, moveIndex + REQUEST_PPMOVE1_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].pp[moveIndex]), &gBattleMons[gActiveBattler].pp[moveIndex]);
                MarkBattlerForControllerExec(gActiveBattler);

                PREPARE_MOVE_BUFFER(gBattleTextBuff1, gBattleMons[gBattlerAttacker].moves[moveIndex])
            }
        }
        else
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }
    }
}

static void Cmd_dofaintanimation(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        BtlController_EmitFaintAnimation(B_COMM_TO_CONTROLLER);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += 2;
    }
}

static void Cmd_cleareffectsonfaint(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

        if (!(gBattleTypeFlags & BATTLE_TYPE_ARENA) || gBattleMons[gActiveBattler].hp == 0)
        {
            gBattleMons[gActiveBattler].status1 = 0;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].status1), &gBattleMons[gActiveBattler].status1);
            MarkBattlerForControllerExec(gActiveBattler);
        }

        FaintClearSetData(); // Effects like attractions, trapping, etc.
        gBattlescriptCurrInstr += 2;
    }
}

static void Cmd_jumpifstatus(void)
{
    u8 battler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
    u32 flags = T2_READ_32(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE32BIT);

    if (gBattleMons[battler].status1 & flags && gBattleMons[battler].hp != 0)
        gBattlescriptCurrInstr = jumpPtr;
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE32BIT + DSIZEPTR;
}

static void Cmd_jumpifstatus2(void)
{
    u8 battler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
    u32 flags = T2_READ_32(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE32BIT);

    if (gBattleMons[battler].status2 & flags && gBattleMons[battler].hp != 0)
        gBattlescriptCurrInstr = jumpPtr;
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE32BIT + DSIZEPTR;
}

static void Cmd_jumpifability(void)
{
    u8 battler;
    u8 ability = gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT);

    if (gBattlescriptCurrInstr[DSIZE8BIT] == BS_ATTACKER_SIDE)
    {
        battler = AbilityBattleEffects(ABILITYEFFECT_CHECK_BATTLER_SIDE, gBattlerAttacker, ability, 0, 0);
        if (battler)
        {
            gLastUsedAbility = ability;
            gBattlescriptCurrInstr = jumpPtr;
            RecordAbilityBattle(battler - 1, gLastUsedAbility);
            gBattleScripting.battlerWithAbility = battler - 1;
        }
        else
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }
    }
    else if (gBattlescriptCurrInstr[DSIZE8BIT] == BS_NOT_ATTACKER_SIDE)
    {
        battler = AbilityBattleEffects(ABILITYEFFECT_CHECK_OTHER_SIDE, gBattlerAttacker, ability, 0, 0);
        if (battler)
        {
            gLastUsedAbility = ability;
            gBattlescriptCurrInstr = jumpPtr;
            RecordAbilityBattle(battler - 1, gLastUsedAbility);
            gBattleScripting.battlerWithAbility = battler - 1;
        }
        else
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }
    }
    else
    {
        battler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
        if (gBattleMons[battler].ability == ability)
        {
            gLastUsedAbility = ability;
            gBattlescriptCurrInstr = jumpPtr;
            RecordAbilityBattle(battler, gLastUsedAbility);
            gBattleScripting.battlerWithAbility = battler;
        }
        else
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }
    }
}

static void Cmd_jumpifsideaffecting(void)
{
    u8 side;
    u16 flags;
    const u8 *jumpPtr;

    if (gBattlescriptCurrInstr[DSIZE8BIT] == BS_ATTACKER)
        side = GET_BATTLER_SIDE(gBattlerAttacker);
    else
        side = GET_BATTLER_SIDE(gBattlerTarget);

    flags = T2_READ_16(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE16BIT);

    if (gSideStatuses[side] & flags)
        gBattlescriptCurrInstr = jumpPtr;
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE16BIT + DSIZEPTR;
}

static void Cmd_jumpifstat(void)
{
    u8 ret = 0;
    u8 battler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
    u8 value = gBattleMons[battler].statStages[gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE8BIT]];

    switch (gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT])
    {
    case CMP_EQUAL:
        if (value == gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT])
            ret++;
        break;
    case CMP_NOT_EQUAL:
        if (value != gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT])
            ret++;
        break;
    case CMP_GREATER_THAN:
        if (value > gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT])
            ret++;
        break;
    case CMP_LESS_THAN:
        if (value < gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT])
            ret++;
        break;
    case CMP_COMMON_BITS:
        if (value & gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT])
            ret++;
        break;
    case CMP_NO_COMMON_BITS:
        if (!(value & gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT]))
            ret++;
        break;
    }

    if (ret)
        gBattlescriptCurrInstr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

static void Cmd_jumpifstatus3condition(void)
{
    u32 status;
    const u8 *jumpPtr;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
    status = T2_READ_32(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE32BIT + DSIZE8BIT);

    if (gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZE32BIT])
    {
        if ((gStatuses3[gActiveBattler] & status) != 0)
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE32BIT + DSIZE8BIT + DSIZEPTR;
        else
            gBattlescriptCurrInstr = jumpPtr;
    }
    else
    {
        if ((gStatuses3[gActiveBattler] & status) != 0)
            gBattlescriptCurrInstr = jumpPtr;
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE32BIT + DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_jumpiftype(void)
{
    u8 battler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
    u8 type = gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT);

    if (IS_BATTLER_OF_TYPE(battler, type))
        gBattlescriptCurrInstr = jumpPtr;
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

// Moemon Co-op: per-owner EXP shares (see Cmd_getexp)
static u16 sMpCoopExp[3], sMpCoopShareExp[3];
// Moemon Co-op: catch EXP. Set by VARIOUS_MP_CATCH_EXP just before the getexp that follows "Gotcha!": the share of
// a faint's EXP the caught Pokemon is worth (the damage dealt, 10-100%). 0 = an ordinary getexp.
static u8 sMpCatchExpPercent;

// Moemon Kai (the user, 2026-11-06): once an Elite Four is beaten, with LEVEL SCALING on, every POKéMON that fought
// gets the whole EXP instead of a share of it: the Elite Four of the region the player is in (HOENN's beaten gave a
// host the whole EXP in KANTO while friends there shared theirs: the EXP audit, 2026-11-17)
static bool8 MpExpUnsplit(void)
{
    return MP_LevelScaling() && MP_Region_ClearedHere();
}

static u8 MpHoldEffectOf(u8 slot)
{
    u16 item = GetMonData(&gPlayerParty[slot], MON_DATA_HELD_ITEM);
    return item == ITEM_ENIGMA_BERRY ? gSaveBlock1Ptr->enigmaBerry.holdEffect : GetItemHoldEffect(item);
}

// Moemon Kai: EXP Share holders get all the EXP a POKéMON that fought got (each of them: several don't split it),
// half again when one that fought (of SLOTS FIRST..FIRST + COUNT - 1) holds a LUCKY EGG (+50%, the user 2026-11-14)
static u16 MpExpShareFor(u16 battlerExp, s32 sentIn, u8 first, u8 count)
{
    u8 i;
    for (i = first; i < first + count; i++)
        if ((gBitTable[i] & sentIn) && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0
         && MpHoldEffectOf(i) == HOLD_EFFECT_LUCKY_EGG)
            return min(0xFFFF, battlerExp * 150 / 100);
    return battlerExp;
}

static void MpCoopSplitExp(u16 calculatedExp, s32 sentIn)
{
    u8 owner, i, size = MP_Coop_SeatSize();   // 3 per player, 2 in a triple

    for (owner = 0; owner < PARTY_SIZE / size; owner++)
    {
        s32 viaSentIn = 0, viaExpShare = 0;
        for (i = owner * size; i < (owner + 1) * size; i++)
        {
            u16 item;
            u8 holdEffect;
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(&gPlayerParty[i], MON_DATA_HP) == 0)
                continue;
            if (gBitTable[i] & sentIn)
                viaSentIn++;
            item = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
            holdEffect = (item == ITEM_ENIGMA_BERRY) ? gSaveBlock1Ptr->enigmaBerry.holdEffect : GetItemHoldEffect(item);
            if (holdEffect == HOLD_EFFECT_EXP_SHARE)
                viaExpShare++;
        }
        // (Moemon Kai: no halving for the EXP Share; the whole EXP to each one that fought after the League)
        sMpCoopExp[owner] = max(1, viaSentIn == 0 || MpExpUnsplit() ? calculatedExp : calculatedExp / viaSentIn);
        sMpCoopShareExp[owner] = viaExpShare ? MpExpShareFor(sMpCoopExp[owner], sentIn, owner * size, size) : 0;
    }
}

// Moemon Co-op: every player's EXP at the same time, so a co-op battle goes at a
// single battle's pace. One "gained EXP" line (each screen names its own
// Pokémon), every player's EXP given in the same frame (each to their own
// battler; the other games mirror it), then per round of level-ups one "grew to
// LV." line, every player's stat boxes and "forget a move?" choices at the same
// time on their own game (the host waits for all of them: mpcoopresolve), and
// one line for the moves learned. States 10 to 15 of Cmd_getexp.
static EWRAM_DATA u16 sMpGain[PARTY_SIZE] = {0};
static EWRAM_DATA u8 sMpGainBoosted = 0, sMpEmitted = 0, sMpLeveled = 0, sMpLearnMask = 0;
static EWRAM_DATA u16 sMpLearnMoves[PARTY_SIZE] = {0};
static EWRAM_DATA u8 sMpEmitBattler[PARTY_SIZE] = {0};
static EWRAM_DATA u16 sMpBefore[PARTY_SIZE][NUM_STATS] = {0};

static u8 MpCoopSeats(void)
{
    return MP_Coop_SeatSize() == 2 ? 3 : 2;
}

static void MpCoopExpBegin(s32 sentIn, u8 fainted)
{
    u8 slot, size = MP_Coop_SeatSize();
    sMpGainBoosted = sMpEmitted = sMpLeveled = 0;
    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gPlayerParty[slot];
        u16 item = GetMonData(mon, MON_DATA_HELD_ITEM);
        u8 holdEffect = item == ITEM_ENIGMA_BERRY ? gSaveBlock1Ptr->enigmaBerry.holdEffect : GetItemHoldEffect(item);
        u8 owner = slot / size;
        u32 gain;
        bool8 boosted = FALSE;

        sMpGain[slot] = 0;
        if (owner >= MpCoopSeats() || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE
         || GetMonData(mon, MON_DATA_HP) == 0 || GetMonData(mon, MON_DATA_LEVEL) >= MAX_LEVEL)
            continue;
        if (!(sentIn & gBitTable[slot]) && holdEffect != HOLD_EFFECT_EXP_SHARE)
            continue;
        gain = (sentIn & gBitTable[slot]) ? sMpCoopExp[owner] : 0;
        if (holdEffect == HOLD_EFFECT_EXP_SHARE && !(sentIn & gBitTable[slot]))   // (one that fought: its own)
            gain = sMpCoopShareExp[owner];
        if (holdEffect == HOLD_EFFECT_LUCKY_EGG)
            gain = gain * 150 / 100;   // LUCKY EGG +50% (the user, 2026-11-14; was +100%)
        if (gBattleTypeFlags & BATTLE_TYPE_TRAINER && !gMpCoopWild)
            gain = gain * 150 / 100;
        if (MP_Coop_IsTradedMon(slot))
        {
            gain = gain * 150 / 100;
            boosted = TRUE;
        }
        if (MP_Coop_ExpBonusFor(slot) && gain)
        {
            gain = gain * (100 + MP_Coop_ExpBonusFor(slot)) / 100;
            boosted = TRUE;
        }
        {
            // the EXP CURVE last, on this POKeMON's own level and its owner's ceiling (mp_expcurve.c)
            bool8 up;
            gain = MP_ExpCurve_Apply(gain, GetMonData(mon, MON_DATA_LEVEL), MP_Coop_ExpCeilingFor(slot), &up);
            if (up)
                boosted = TRUE;
        }
        if (gain == 0)
            continue;
        sMpGain[slot] = gain > 0xFFFF ? 0xFFFF : gain;
        if (boosted)
            sMpGainBoosted |= gBitTable[slot];
        MonGainEVs(mon, gBattleMons[fainted].species);
        MPNet_Log("co-op exp: slot %d +%d (bonus %d%%)", slot, (int)sMpGain[slot], MP_Coop_ExpBonusFor(slot));
    }
}

static void MpCoopUpdateBattleMon(u8 slot)
{
    u8 b;
    for (b = 0; b < gBattlersCount; b++)
    {
        struct Pokemon *mon = &gPlayerParty[slot];
        if (GetBattlerSide(b) != B_SIDE_PLAYER || gBattlerPartyIndexes[b] != slot || gBattleMons[b].hp == 0)
            continue;
        gBattleMons[b].level = GetMonData(mon, MON_DATA_LEVEL);
        gBattleMons[b].hp = GetMonData(mon, MON_DATA_HP);
        gBattleMons[b].maxHP = GetMonData(mon, MON_DATA_MAX_HP);
        gBattleMons[b].attack = GetMonData(mon, MON_DATA_ATK);
        gBattleMons[b].defense = GetMonData(mon, MON_DATA_DEF);
        gBattleMons[b].speed = GetMonData(mon, MON_DATA_SPEED);
        gBattleMons[b].spAttack = GetMonData(mon, MON_DATA_SPATK);
        gBattleMons[b].spDefense = GetMonData(mon, MON_DATA_SPDEF);
    }
}

static void MpCoopGiveMoveToBattleMons(u8 slot, u16 move)
{
    u8 b;
    for (b = 0; b < gBattlersCount; b++)
        if (GetBattlerSide(b) == B_SIDE_PLAYER && gBattlerPartyIndexes[b] == slot
         && !(gBattleMons[b].status2 & STATUS2_TRANSFORMED))
        {
            GiveMoveToBattleMon(&gBattleMons[b], move);
            MPNet_Log("co-op levels: slot %d learned %d (battler %d)", slot, move, b);
        }
}

// Moemon Kai: a battle's EXP levels straight to the next level that teaches a move (pokemon.c MP_LevelUpStop): the
// level before each EXP update, so every level gained still counts for friendship as Emerald's one at a time did
static u8 sMpLevelBefore[PARTY_SIZE];

static void MpGrewFriendship(u8 slot)
{
    u8 now = GetMonData(&gPlayerParty[slot], MON_DATA_LEVEL), n;
    n = now > sMpLevelBefore[slot] ? now - sMpLevelBefore[slot] : 1;
    while (n--)
        AdjustFriendship(&gPlayerParty[slot], FRIENDSHIP_EVENT_GROW_LEVEL);
    sMpLevelBefore[slot] = now;
}

static void MpCoopExpStep(void)
{
    u8 slot, seat, size = MP_Coop_SeatSize();

    if (gBattleControllerExecFlags)
        return;
    switch (gBattleScripting.getexpState)
    {
    case 10: // the one "gained EXP" line
        for (slot = 0; slot < PARTY_SIZE && !sMpGain[slot]; slot++)
            ;
        if (slot == PARTY_SIZE)
        {
            gBattleScripting.getexpState = 6;
            break;
        }
        if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) && !gBattleStruct->wildVictorySong && !sMpCatchExpPercent)
        {
            BattleStopLowHpSound();
            PlayBGM(MP_RegionVictorySong(MUS_VICTORY_WILD));   // Moemon Kai: JOHTO's own
            gBattleStruct->wildVictorySong++;
        }
        // gains in buffer 1 (u16 per slot), boosted mask in buffer 2: each screen words it (BufferStringBattle)
        for (slot = 0; slot < PARTY_SIZE; slot++)
        {
            gBattleTextBuff1[slot * 2] = sMpGain[slot];
            gBattleTextBuff1[slot * 2 + 1] = sMpGain[slot] >> 8;
        }
        gBattleTextBuff2[0] = sMpGainBoosted;
        PrepareStringBattle(STRINGID_MP_EXP_ALL, GetBattlerAtPosition(B_POSITION_PLAYER_LEFT));
        gBattleScripting.getexpState = 11;
        break;
    case 11: // give: one Pokémon per player at a time, all players at once
        sMpEmitted = 0;
        for (seat = 0; seat < MpCoopSeats(); seat++)
        {
            for (slot = seat * size; slot < (seat + 1) * size; slot++)
            {
                struct Pokemon *mon = &gPlayerParty[slot];
                if (!sMpGain[slot])
                    continue;
                if (GetMonData(mon, MON_DATA_LEVEL) >= MAX_LEVEL)
                {
                    sMpGain[slot] = 0;
                    continue;
                }
                sMpBefore[slot][STAT_HP]    = GetMonData(mon, MON_DATA_MAX_HP);
                sMpBefore[slot][STAT_ATK]   = GetMonData(mon, MON_DATA_ATK);
                sMpBefore[slot][STAT_DEF]   = GetMonData(mon, MON_DATA_DEF);
                sMpBefore[slot][STAT_SPEED] = GetMonData(mon, MON_DATA_SPEED);
                sMpBefore[slot][STAT_SPATK] = GetMonData(mon, MON_DATA_SPATK);
                sMpBefore[slot][STAT_SPDEF] = GetMonData(mon, MON_DATA_SPDEF);
                gActiveBattler = seat * 2;   // the player's own battler (link player i = battler 2i)
                gBattleBufferB[gActiveBattler][0] = 0;
                sMpLevelBefore[slot] = GetMonData(mon, MON_DATA_LEVEL);
                sMpEmitBattler[slot] = gActiveBattler;
                BtlController_EmitExpUpdate(B_COMM_TO_CONTROLLER, slot, sMpGain[slot]);
                MarkBattlerForControllerExec(gActiveBattler);
                sMpEmitted |= gBitTable[slot];
                break;
            }
        }
        gBattleScripting.getexpState = sMpEmitted ? 12 : 6;
        break;
    case 12: // results: level-ups this round
        sMpLeveled = 0;
        for (slot = 0; slot < PARTY_SIZE; slot++)
        {
            u8 b = sMpEmitBattler[slot];
            if (!(sMpEmitted & gBitTable[slot]))
                continue;
            if (gBattleBufferB[b][0] == CONTROLLER_TWORETURNVALUES && gBattleBufferB[b][1] == RET_VALUE_LEVELED_UP)
            {
                sMpGain[slot] = gBattleBufferB[b][2] | (gBattleBufferB[b][3] << 8);
                sMpLeveled |= gBitTable[slot];
                gLeveledUpInBattle |= gBitTable[slot];
                MpGrewFriendship(slot);   // (Moemon Kai: once a level, several at once too)
                MpCoopUpdateBattleMon(slot);
            }
            else
            {
                sMpGain[slot] = 0;
            }
        }
        sMpEmitted = 0;
        if (!sMpLeveled)
        {
            gBattleScripting.getexpState = 11;
            break;
        }
        // levels in buffer 1 (0 = didn't level this round)
        for (slot = 0; slot < PARTY_SIZE; slot++)
            gBattleTextBuff1[slot] = (sMpLeveled & gBitTable[slot]) ? GetMonData(&gPlayerParty[slot], MON_DATA_LEVEL) : 0;
        BattleScriptPushCursor();
        gBattlescriptCurrInstr = BattleScript_MpCoopGrew;
        gBattleScripting.getexpState = 14;
        break;
    case 14: // the moves they learn at the new level without forgetting one; the rest go to state 15
    {
        sMpLearnMask = 0;
        memset(sMpLearnMoves, 0, sizeof(sMpLearnMoves));
        MP_Coop_ResolveReset();
        for (slot = 0; slot < PARTY_SIZE; slot++)
        {
            struct Pokemon *mon = &gPlayerParty[slot];
            u16 move;
            if (!(sMpLeveled & gBitTable[slot]))
                continue;
            MP_Coop_ResolveAddBox(slot, sMpBefore[slot]);
            for (move = MonTryLearningNewMove(mon, TRUE); move != MOVE_NONE; move = MonTryLearningNewMove(mon, FALSE))
            {
                if (move == MON_ALREADY_KNOWS_MOVE)
                    continue;
                if (move == MON_HAS_MAX_MOVES)
                {
                    MP_Coop_ResolveAddLearn(slot, gMoveToLearn);   // its owner picks one to forget
                    continue;
                }
                MpCoopGiveMoveToBattleMons(slot, move);
                sMpLearnMoves[slot] = move;
                sMpLearnMask |= gBitTable[slot];
            }
        }
        sMpLeveled = 0;
        gBattleScripting.getexpState = 15;
        break;
    }
    case 15: // everyone at once, each on their own game: stat boxes, moves to forget; then one "learned" line
        gBattleScripting.getexpState = 11;   // what's left of their EXP, and the next ones
        gBattleScripting.learnMoveState = 0;
        BattleScriptPushCursor();
        gBattlescriptCurrInstr = BattleScript_MpCoopResolve;
        break;
    }
}

bool8 U3D_Subway_InBattle(void);   // Moemon Kai (src/unova/u3d_subway.c)

static void Cmd_getexp(void)
{
    u16 item;
    s32 i; // also used as stringId
    u8 holdEffect;
    s32 sentIn;
    s32 viaExpShare = 0;
    u16 *exp = &gBattleStruct->expValue;

    gBattlerFainted = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    sentIn = gSentPokesToOpponent[gBattlerFainted >> 1];

    switch (gBattleScripting.getexpState)
    {
    case 0: // check if should receive exp at all
        if (GetBattlerSide(gBattlerFainted) != B_SIDE_OPPONENT || (!gMpCoopBattle && gBattleTypeFlags &
             (BATTLE_TYPE_LINK
              | BATTLE_TYPE_RECORDED_LINK
              | BATTLE_TYPE_TRAINER_HILL
              | BATTLE_TYPE_FRONTIER
              | BATTLE_TYPE_SAFARI
              | BATTLE_TYPE_BATTLE_TOWER
              | BATTLE_TYPE_EREADER_TRAINER))
            || U3D_Subway_InBattle()   // Moemon Kai: UNOVA's BATTLE SUBWAY gives none (src/unova/u3d_subway.c)
            || Orre_CourseBattle())    // ... and MT. BATTLE's course for coupons (src/orre/orre_battle.c)
        {
            gBattleScripting.getexpState = 6; // goto last case
        }
        else
        {
            gBattleScripting.getexpState++;
            gBattleStruct->givenExpMons |= gBitTable[gBattlerPartyIndexes[gBattlerFainted]];
        }
        break;
    case 1: // calculate experience points to redistribute
        {
            u16 calculatedExp;
            s32 viaSentIn;

            for (viaSentIn = 0, i = 0; i < PARTY_SIZE; i++)
            {
                if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(&gPlayerParty[i], MON_DATA_HP) == 0)
                    continue;
                if (gBitTable[i] & sentIn)
                    viaSentIn++;

                item = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);

                if (item == ITEM_ENIGMA_BERRY)
                    holdEffect = gSaveBlock1Ptr->enigmaBerry.holdEffect;
                else
                    holdEffect = GetItemHoldEffect(item);

                if (holdEffect == HOLD_EFFECT_EXP_SHARE)
                    viaExpShare++;
            }

            // (Moemon Co-op: the EXP CURVE's SCALED works it out 5 levels under the foe's scaled level: mp_expcurve.c)
            calculatedExp = gSpeciesInfo[gBattleMons[gBattlerFainted].species].expYield
                          * MP_ExpCurve_FoeLevel(gBattleMons[gBattlerFainted].level) / 7;
            // Moemon Co-op: a caught Pokemon is worth the share of its HP that was knocked off
            if (sMpCatchExpPercent)
                calculatedExp = max(1, (u32)calculatedExp * sMpCatchExpPercent / 100);
            {
                u32 Unova_PassPower_Apply(u8 kind, u32 v);   // Moemon Kai: EXP. POINT POWER (src/unova/u3d_entralink.c)
                calculatedExp = max(1, min(0xFFFF, Unova_PassPower_Apply(7, calculatedExp)));
            }

            // Moemon Co-op: each player gets a full share, split only among their own
            // Pokémon (party slots 0-2 = the master's, 3-5 = the partner's)
            if (gMpCoopBattle)
                MpCoopSplitExp(calculatedExp, sentIn);

            // Moemon Kai: the EXP Share no longer halves anything: each holder gets what one that fought got (with
            // its LUCKY EGG), and after the League with LEVEL SCALING on each one that fought gets the whole EXP
            *exp = MpExpUnsplit() ? calculatedExp : SAFE_DIV(calculatedExp, viaSentIn);
            if (*exp == 0)
                *exp = 1;
            gExpShareExp = viaExpShare ? MpExpShareFor(viaSentIn ? *exp : calculatedExp, sentIn, 0, PARTY_SIZE) : 0;
            if (!gMpCoopBattle)
                MPNet_Log("exp: %d from the foe (species %d Lv%d, worked out at Lv%d), %d each of %d that fought (unsplit %d), EXP Share %d",
                          calculatedExp, gBattleMons[gBattlerFainted].species, gBattleMons[gBattlerFainted].level,
                          MP_ExpCurve_FoeLevel(gBattleMons[gBattlerFainted].level), *exp, (int)viaSentIn, MpExpUnsplit(),
                          gExpShareExp);

            gBattleScripting.getexpState++;
            gBattleStruct->expGetterMonId = 0;
            gBattleStruct->sentInPokes = sentIn;
            // Moemon Co-op: everyone's EXP at once (MpCoopExpStep)
            if (gMpCoopBattle)
            {
                MpCoopExpBegin(sentIn, gBattlerFainted);
                gBattleScripting.getexpState = 10;
                break;
            }
        }
        // fall through
    case 2: // set exp value to the poke in expgetter_id and print message
        if (gBattleControllerExecFlags == 0)
        {
            if (gMpCoopBattle)
            {
                u8 owner = gBattleStruct->expGetterMonId / MP_Coop_SeatSize();
                *exp = sMpCoopExp[owner];
                gExpShareExp = sMpCoopShareExp[owner];
            }
            item = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_HELD_ITEM);

            if (item == ITEM_ENIGMA_BERRY)
                holdEffect = gSaveBlock1Ptr->enigmaBerry.holdEffect;
            else
                holdEffect = GetItemHoldEffect(item);

            if (holdEffect != HOLD_EFFECT_EXP_SHARE && !(gBattleStruct->sentInPokes & 1))
            {
                *(&gBattleStruct->sentInPokes) >>= 1;
                gBattleScripting.getexpState = 5;
                gBattleMoveDamage = 0; // used for exp
            }
            else if (GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL) == MAX_LEVEL)
            {
                *(&gBattleStruct->sentInPokes) >>= 1;
                gBattleScripting.getexpState = 5;
                gBattleMoveDamage = 0; // used for exp
            }
            else if (!gMpCoopBattle && Orre_Shadow_Is(&gPlayerParty[gBattleStruct->expGetterMonId]))
            {
                // Moemon Kai: a Shadow Pokémon takes no EXP of its own: Colosseum keeps it (from the gauge's level 3) to
                // give back when it's purified, with no message (fight_range_80211A00.c)
                u32 shadowExp = (gBattleStruct->sentInPokes & 1) ? *exp : (holdEffect == HOLD_EFFECT_EXP_SHARE ? gExpShareExp : 0);
                if (holdEffect == HOLD_EFFECT_LUCKY_EGG)
                    shadowExp = shadowExp * 150 / 100;   // (LUCKY EGG +50%)
                if (gBattleTypeFlags & BATTLE_TYPE_TRAINER && !gMpCoopWild)
                    shadowExp = shadowExp * 150 / 100;
                if (GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_HP))
                    Orre_Shadow_TakeExp(&gPlayerParty[gBattleStruct->expGetterMonId], shadowExp);
                *(&gBattleStruct->sentInPokes) >>= 1;
                gBattleScripting.getexpState = 5;
                gBattleMoveDamage = 0; // used for exp
            }
            else
            {
                // music change in wild battle after fainting a poke
                if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) && gBattleMons[0].hp != 0 && !gBattleStruct->wildVictorySong
                 && !sMpCatchExpPercent)
                {
                    BattleStopLowHpSound();
                    PlayBGM(MP_RegionVictorySong(MUS_VICTORY_WILD));   // Moemon Kai: JOHTO's own
                    gBattleStruct->wildVictorySong++;
                }

                if (GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_HP))
                {
                    if (gBattleStruct->sentInPokes & 1)
                        gBattleMoveDamage = *exp;
                    else
                        gBattleMoveDamage = 0;

                    if (holdEffect == HOLD_EFFECT_EXP_SHARE && !(gBattleStruct->sentInPokes & 1))
                        gBattleMoveDamage = gExpShareExp;   // (Moemon Kai: one that fought keeps its own)
                    if (holdEffect == HOLD_EFFECT_LUCKY_EGG)
                        gBattleMoveDamage = gBattleMoveDamage * 150 / 100;   // LUCKY EGG +50% (the user, 2026-11-14; was +100%)
                    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER && !gMpCoopWild)
                        gBattleMoveDamage = (gBattleMoveDamage * 150) / 100;

                    // Moemon Co-op: the partner's Pokémon are theirs, not traded (traded Moemon keep
                    // their boost, though they obey like the player's own: battle_util.c)
                    // (a MoeGatcha prize is the player's own, not traded: no boost, the EXP audit 2026-11-17)
                    if (gMpCoopBattle ? MP_Coop_IsTradedMon(gBattleStruct->expGetterMonId)
                                      : IsTradedMon(&gPlayerParty[gBattleStruct->expGetterMonId])
                                        && !MP_OtIsGacha(GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_OT_ID)))
                    {
                        // check if the Pokémon doesn't belong to the player
                        if (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER && gBattleStruct->expGetterMonId >= 3)
                        {
                            i = STRINGID_EMPTYSTRING4;
                        }
                        else
                        {
                            gBattleMoveDamage = (gBattleMoveDamage * 150) / 100;
                            i = STRINGID_ABOOSTED;
                        }
                    }
                    else
                    {
                        i = STRINGID_EMPTYSTRING4;
                    }

                    // Moemon Co-op: buddy bonus for playing together ("gained a boosted")
                    // (co-op: the owner's own bonus, MP_Coop_ExpBonusFor)
                    if (MP_Coop_ExpBonusFor(gBattleStruct->expGetterMonId) && gBattleMoveDamage)
                    {
                        // buddy bonus + TOGETHER (capped) + badge catch-up
                        gBattleMoveDamage = (gBattleMoveDamage * (100 + MP_Coop_ExpBonusFor(gBattleStruct->expGetterMonId))) / 100;
                        if (!(gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER && gBattleStruct->expGetterMonId >= 3))
                            i = STRINGID_ABOOSTED;
                    }

                    // Moemon Co-op: the EXP CURVE last, on this POKeMON's own level (mp_expcurve.c): more below the
                    // area's ceiling ("a boosted"), less far past it
                    {
                        u8 getter = gBattleStruct->expGetterMonId;
                        bool8 up;
                        gBattleMoveDamage = MP_ExpCurve_Apply(gBattleMoveDamage, GetMonData(&gPlayerParty[getter], MON_DATA_LEVEL),
                                                              gMpCoopBattle ? MP_Coop_ExpCeilingFor(getter) : MP_ExpCurve_Ceiling(), &up);
                        if (up && !(gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER && getter >= 3))
                            i = STRINGID_ABOOSTED;
                    }

                    // get exp getter battler
                    if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
                    {
                        if (gBattlerPartyIndexes[2] == gBattleStruct->expGetterMonId && !(gAbsentBattlerFlags & gBitTable[2]))
                            gBattleStruct->expGetterBattlerId = 2;
                        else if (!(gAbsentBattlerFlags & gBitTable[0]))
                            gBattleStruct->expGetterBattlerId = 0;
                        else
                            gBattleStruct->expGetterBattlerId = 2;
                    }
                    else
                    {
                        gBattleStruct->expGetterBattlerId = 0;
                    }

                    PREPARE_MON_NICK_WITH_PREFIX_BUFFER(gBattleTextBuff1, gBattleStruct->expGetterBattlerId, gBattleStruct->expGetterMonId);
                    // buffer 'gained' or 'gained a boosted'
                    PREPARE_STRING_BUFFER(gBattleTextBuff2, i);
                    PREPARE_WORD_NUMBER_BUFFER(gBattleTextBuff3, 5, gBattleMoveDamage);

                    if (!gMpCoopBattle)
                        MPNet_Log("exp: slot %d +%d", gBattleStruct->expGetterMonId, (int)gBattleMoveDamage);
                    if (gMpCoopBattle)
                        MPNet_Log("co-op exp: slot %d +%d (bonus %d%%)", gBattleStruct->expGetterMonId,
                                  (int)gBattleMoveDamage, MP_Coop_ExpBonusFor(gBattleStruct->expGetterMonId));
                    PrepareStringBattle(STRINGID_PKMNGAINEDEXP, gBattleStruct->expGetterBattlerId);
                    MonGainEVs(&gPlayerParty[gBattleStruct->expGetterMonId], gBattleMons[gBattlerFainted].species);
                }
                gBattleStruct->sentInPokes >>= 1;
                gBattleScripting.getexpState++;
            }
        }
        break;
    case 3: // Set stats and give exp
        if (gBattleControllerExecFlags == 0)
        {
            gBattleBufferB[gBattleStruct->expGetterBattlerId][0] = 0;
            if (GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_HP) && GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL) != MAX_LEVEL)
            {
                gBattleResources->beforeLvlUp->stats[STAT_HP]    = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_MAX_HP);
                gBattleResources->beforeLvlUp->stats[STAT_ATK]   = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_ATK);
                gBattleResources->beforeLvlUp->stats[STAT_DEF]   = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_DEF);
                gBattleResources->beforeLvlUp->stats[STAT_SPEED] = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPEED);
                gBattleResources->beforeLvlUp->stats[STAT_SPATK] = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPATK);
                gBattleResources->beforeLvlUp->stats[STAT_SPDEF] = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPDEF);

                gActiveBattler = gBattleStruct->expGetterBattlerId;
                sMpLevelBefore[gBattleStruct->expGetterMonId] = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL);
                BtlController_EmitExpUpdate(B_COMM_TO_CONTROLLER, gBattleStruct->expGetterMonId, gBattleMoveDamage);
                MarkBattlerForControllerExec(gActiveBattler);
            }
            gBattleScripting.getexpState++;
        }
        break;
    case 4: // lvl up if necessary
        if (gBattleControllerExecFlags == 0)
        {
            gActiveBattler = gBattleStruct->expGetterBattlerId;
            if (gBattleBufferB[gActiveBattler][0] == CONTROLLER_TWORETURNVALUES && gBattleBufferB[gActiveBattler][1] == RET_VALUE_LEVELED_UP)
            {
                if (gBattleTypeFlags & BATTLE_TYPE_TRAINER && gBattlerPartyIndexes[gActiveBattler] == gBattleStruct->expGetterMonId)
                    HandleLowHpMusicChange(&gPlayerParty[gBattlerPartyIndexes[gActiveBattler]], gActiveBattler);

                PREPARE_MON_NICK_WITH_PREFIX_BUFFER(gBattleTextBuff1, gActiveBattler, gBattleStruct->expGetterMonId);
                PREPARE_BYTE_NUMBER_BUFFER(gBattleTextBuff2, 3, GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL));

                BattleScriptPushCursor();
                gLeveledUpInBattle |= gBitTable[gBattleStruct->expGetterMonId];
                gBattlescriptCurrInstr = BattleScript_LevelUp;
                gBattleMoveDamage = (gBattleBufferB[gActiveBattler][2] | (gBattleBufferB[gActiveBattler][3] << 8));
                MpGrewFriendship(gBattleStruct->expGetterMonId);   // (Moemon Kai: once a level, several at once too)
                MPNet_Log("exp: slot %d grew to Lv%d", gBattleStruct->expGetterMonId, GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL));

                // update battle mon structure after level up
                if (gBattlerPartyIndexes[0] == gBattleStruct->expGetterMonId && gBattleMons[0].hp)
                {
                    gBattleMons[0].level = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL);
                    gBattleMons[0].hp = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_HP);
                    gBattleMons[0].maxHP = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_MAX_HP);
                    gBattleMons[0].attack = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_ATK);
                    gBattleMons[0].defense = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_DEF);
                    // Speed is duplicated, likely due to a copy-paste error.
                    gBattleMons[0].speed = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPEED);
                    gBattleMons[0].speed = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPEED);
                    gBattleMons[0].spAttack = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPATK);
                    gBattleMons[0].spDefense = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPDEF);
                }

                if (gBattlerPartyIndexes[2] == gBattleStruct->expGetterMonId && gBattleMons[2].hp && (gBattleTypeFlags & BATTLE_TYPE_DOUBLE))
                {
                    gBattleMons[2].level = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL);
                    gBattleMons[2].hp = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_HP);
                    gBattleMons[2].maxHP = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_MAX_HP);
                    gBattleMons[2].attack = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_ATK);
                    gBattleMons[2].defense = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_DEF);
                    gBattleMons[2].speed = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPEED);
                    // Speed is duplicated again, but Special Defense is missing.
#ifdef BUGFIX
                    gBattleMons[2].spDefense = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPDEF);
#else
                    gBattleMons[2].speed = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPEED);
#endif
                    gBattleMons[2].spAttack = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPATK);
                }
                // Moemon Co-op: a Triple Battle's third player-side Pokémon (battler 4) levels up too
                if (gIsTripleBattle)
                    MpCoopUpdateBattleMon(gBattleStruct->expGetterMonId);
                gBattleScripting.getexpState = 5;
            }
            else
            {
                gBattleMoveDamage = 0;
                gBattleScripting.getexpState = 5;
            }
        }
        break;
    case 5: // looper increment
        if (gBattleMoveDamage) // there is exp to give, goto case 3 that gives exp
        {
            gBattleScripting.getexpState = 3;
        }
        else
        {
            gBattleStruct->expGetterMonId++;
            if (gBattleStruct->expGetterMonId < PARTY_SIZE)
                gBattleScripting.getexpState = 2; // loop again
            else
                gBattleScripting.getexpState = 6; // we're done
        }
        break;
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
        MpCoopExpStep();
        break;
    case 6: // increment instruction
        if (gBattleControllerExecFlags == 0)
        {
            // not sure why gf clears the item and ability here
            gBattleMons[gBattlerFainted].item = ITEM_NONE;
            gBattleMons[gBattlerFainted].ability = ABILITY_NONE;
            sMpCatchExpPercent = 0;
            gBattlescriptCurrInstr += 2;
        }
        break;
    }
}

// For battles that aren't BATTLE_TYPE_LINK or BATTLE_TYPE_RECORDED_LINK, the only thing this
// command does is check whether the player has won/lost by totaling each team's HP. It then
// sets gBattleOutcome accordingly, if necessary.
static void Cmd_checkteamslost(void)
{
    u16 HP_count = 0;
    s32 i;

    if (gBattleControllerExecFlags)
        return;

    // Get total HP for the player's party to determine if the player has lost
    if (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER && (gPartnerTrainerId == TRAINER_STEVEN_PARTNER || gPartnerTrainerId == TRAINER_STEVEN_PARTNER + 1))   // Moemon Kai: and a JOHTO / KANTO partner (battle_tower.c)
    {
        // In multi battle with Steven, skip his Pokémon
        for (i = 0; i < MULTI_PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) && !MP_SEALED(gPlayerParty, i))
                HP_count += GetMonData(&gPlayerParty[i], MON_DATA_HP);
        }
    }
    else
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) && !MP_SEALED(gPlayerParty, i)
             && (!(gBattleTypeFlags & BATTLE_TYPE_ARENA) || !(gBattleStruct->arenaLostPlayerMons & gBitTable[i])))
            {
                HP_count += GetMonData(&gPlayerParty[i], MON_DATA_HP);
            }
        }
    }
    if (HP_count == 0)
        gBattleOutcome |= B_OUTCOME_LOST;
    HP_count = 0;

    // Get total HP for the enemy's party to determine if the player has won
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gEnemyParty[i], MON_DATA_SPECIES) && !GetMonData(&gEnemyParty[i], MON_DATA_IS_EGG) && !MP_SEALED(gEnemyParty, i)
         && (!(gBattleTypeFlags & BATTLE_TYPE_ARENA) || !(gBattleStruct->arenaLostOpponentMons & gBitTable[i])))
        {
            HP_count += GetMonData(&gEnemyParty[i], MON_DATA_HP);
        }
    }
    if (HP_count == 0)
        gBattleOutcome |= B_OUTCOME_WON;
    // Moemon Kai: POKéMON STADIUM's SELF-KO CLAUSE: a self-destructing move that ends both sides loses for its user
    if (gBattleOutcome == B_OUTCOME_DREW && MP_StadiumClause_SelfKo())
        gBattleOutcome = GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER ? B_OUTCOME_LOST : B_OUTCOME_WON;

    // For link battles that haven't ended, count number of empty battler spots
    // In link multi battles, jump to pointer if more than 1 spot empty
    // In non-multi battles, jump to pointer if 1 spot is missing on both sides
    if (gBattleOutcome == 0 && (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK)))
    {
        s32 emptyPlayerSpots = 0;
        s32 emptyOpponentSpots;

        for (i = 0; i < gBattlersCount; i += 2)
        {
            if ((gBattlerFaintMarks & gBitTable[i]) && (!gSpecialStatuses[i].faintedHasReplacement))
                emptyPlayerSpots++;
        }

        emptyOpponentSpots = 0;
        for (i = 1; i < gBattlersCount; i += 2)
        {
            if ((gBattlerFaintMarks & gBitTable[i]) && (!gSpecialStatuses[i].faintedHasReplacement))
                emptyOpponentSpots++;
        }

        if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
        {
            if (emptyOpponentSpots + emptyPlayerSpots > 1)
                gBattlescriptCurrInstr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
            else
                gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        }
        else
        {
            if (emptyOpponentSpots != 0 && emptyPlayerSpots != 0)
                gBattlescriptCurrInstr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
            else
                gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        }
    }
    else
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void MoveValuesCleanUp(void)
{
    gMoveResultFlags = 0;
    gBattleScripting.dmgMultiplier = 1;
    gCritMultiplier = 1;
    gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
    gBattleCommunication[MISS_TYPE] = 0;
    gHitMarker &= ~HITMARKER_DESTINYBOND;
    gHitMarker &= ~HITMARKER_SYNCHRONIZE_EFFECT;
}

static void Cmd_movevaluescleanup(void)
{
    MoveValuesCleanUp();
    gBattlescriptCurrInstr += 1;
}

static void Cmd_setmultihit(void)
{
    gMultiHitCounter = gBattlescriptCurrInstr[1];
    gBattlescriptCurrInstr += 2;
}

static void Cmd_decrementmultihit(void)
{
    if (--gMultiHitCounter == 0)
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    else
        gBattlescriptCurrInstr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
}

static void Cmd_goto(void)
{
    gBattlescriptCurrInstr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
}

static void Cmd_jumpifbyte(void)
{
    u8 caseID = gBattlescriptCurrInstr[DSIZE8BIT];
    const u8 *memByte = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    u8 value = gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT + DSIZEPTR];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZE8BIT);

    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZE8BIT + DSIZEPTR;

    switch (caseID)
    {
    case CMP_EQUAL:
        if (*memByte == value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_NOT_EQUAL:
        if (*memByte != value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_GREATER_THAN:
        if (*memByte > value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_LESS_THAN:
        if (*memByte < value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_COMMON_BITS:
        if (*memByte & value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_NO_COMMON_BITS:
        if (!(*memByte & value))
            gBattlescriptCurrInstr = jumpPtr;
        break;
    }
}

static void Cmd_jumpifhalfword(void)
{
    u8 caseID = gBattlescriptCurrInstr[DSIZE8BIT];
    const u16 *memHword = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    u16 value = T2_READ_16(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZEPTR);
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZE16BIT);

    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZE16BIT + DSIZEPTR;

    switch (caseID)
    {
    case CMP_EQUAL:
        if (*memHword == value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_NOT_EQUAL:
        if (*memHword != value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_GREATER_THAN:
        if (*memHword > value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_LESS_THAN:
        if (*memHword < value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_COMMON_BITS:
        if (*memHword & value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_NO_COMMON_BITS:
        if (!(*memHword & value))
            gBattlescriptCurrInstr = jumpPtr;
        break;
    }
}

static void Cmd_jumpifword(void)
{
    u8 caseID = gBattlescriptCurrInstr[DSIZE8BIT];
    const u32 *memWord = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    u32 value = T1_READ_32(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZEPTR);
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZE32BIT);

    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZE32BIT + DSIZEPTR;

    switch (caseID)
    {
    case CMP_EQUAL:
        if (*memWord == value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_NOT_EQUAL:
        if (*memWord != value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_GREATER_THAN:
        if (*memWord > value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_LESS_THAN:
        if (*memWord < value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_COMMON_BITS:
        if (*memWord & value)
            gBattlescriptCurrInstr = jumpPtr;
        break;
    case CMP_NO_COMMON_BITS:
        if (!(*memWord & value))
            gBattlescriptCurrInstr = jumpPtr;
        break;
    }
}

static void Cmd_jumpifarrayequal(void)
{
    const u8 *mem1 = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    const u8 *mem2 = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);
    u32 size = gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR + DSIZEPTR];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZE8BIT);

    u8 i;
    for (i = 0; i < size; i++)
    {
        if (*mem1 != *mem2)
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZE8BIT + DSIZEPTR;
            break;
        }
        mem1++, mem2++;
    }

    if (i == size)
        gBattlescriptCurrInstr = jumpPtr;
}

static void Cmd_jumpifarraynotequal(void)
{
    u8 equalBytes = 0;
    const u8 *mem1 = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    const u8 *mem2 = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);
    u32 size = gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR + DSIZEPTR];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZE8BIT);

    u8 i;
    for (i = 0; i < size; i++)
    {
        if (*mem1 == *mem2)
            equalBytes++;
        mem1++, mem2++;
    }

    if (equalBytes != size)
        gBattlescriptCurrInstr = jumpPtr;
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZE8BIT + DSIZEPTR;
}

static void Cmd_setbyte(void)
{
    u8 *memByte = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    *memByte = gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR];

    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_addbyte(void)
{
    u8 *memByte = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    *memByte += gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR];
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_subbyte(void)
{
    u8 *memByte = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    *memByte -= gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR];
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_copyarray(void)
{
    u8 *dest = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    const u8 *src = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);
    s32 size = gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR + DSIZEPTR];

    s32 i;
    for (i = 0; i < size; i++)
        dest[i] = src[i];

    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_copyarraywithindex(void)
{
    u8 *dest = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    const u8 *src = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);
    const u8 *index = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR + DSIZEPTR);
    s32 size = gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZEPTR];

    s32 i;
    for (i = 0; i < size; i++)
        dest[i] = src[i + *index];

    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_orbyte(void)
{
    u8 *memByte = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    *memByte |= gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR];
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_orhalfword(void)
{
    u16 *memHword = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    u16 val = T2_READ_16(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);

    *memHword |= val;
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE16BIT;
}

static void Cmd_orword(void)
{
    u32 *memWord = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    u32 val = T2_READ_32(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);

    *memWord |= val;
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE32BIT;
}

static void Cmd_bicbyte(void)
{
    u8 *memByte = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    *memByte &= ~(gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR]);
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_bichalfword(void)
{
    u16 *memHword = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    u16 val = T2_READ_16(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);

    *memHword &= ~val;
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE16BIT;
}

static void Cmd_bicword(void)
{
    u32 *memWord = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    u32 val = T2_READ_32(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);

    *memWord &= ~val;
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE32BIT;
}

static void Cmd_pause(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        u16 value = T2_READ_16(gBattlescriptCurrInstr + 1);
        if (++gPauseCounterBattle >= value)
        {
            gPauseCounterBattle = 0;
            gBattlescriptCurrInstr += 3;
        }
    }
}

static void Cmd_waitstate(void)
{
    if (gBattleControllerExecFlags == 0)
        gBattlescriptCurrInstr++;
}

static void Cmd_healthbar_update(void)
{
    if (gBattlescriptCurrInstr[1] == BS_TARGET)
        gActiveBattler = gBattlerTarget;
    else
        gActiveBattler = gBattlerAttacker;

    BtlController_EmitHealthBarUpdate(B_COMM_TO_CONTROLLER, gBattleMoveDamage);
    MarkBattlerForControllerExec(gActiveBattler);
    gBattlescriptCurrInstr += 2;
}

static void Cmd_return(void)
{
    BattleScriptPop();
}

static void Cmd_end(void)
{
    if (gBattleTypeFlags & BATTLE_TYPE_ARENA)
        BattleArena_AddSkillPoints(gBattlerAttacker);

    gMoveResultFlags = 0;
    gActiveBattler = 0;
    gCurrentActionFuncId = B_ACTION_TRY_FINISH;
}

static void Cmd_end2(void)
{
    gActiveBattler = 0;
    gCurrentActionFuncId = B_ACTION_TRY_FINISH;
}

// Pops the main function stack
static void Cmd_end3(void)
{
    BattleScriptPop();
    if (gBattleResources->battleCallbackStack->size != 0)
        gBattleResources->battleCallbackStack->size--;
    gBattleMainFunc = gBattleResources->battleCallbackStack->function[gBattleResources->battleCallbackStack->size];
}

static void Cmd_call(void)
{
    BattleScriptPush(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);
    gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
}

static void Cmd_jumpiftype2(void)
{
    u8 battler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);

    if (gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == gBattleMons[battler].types[0] || gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == gBattleMons[battler].types[1])
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

static void Cmd_jumpifabilitypresent(void)
{
    if (AbilityBattleEffects(ABILITYEFFECT_CHECK_ON_FIELD, 0, gBattlescriptCurrInstr[DSIZE8BIT], 0, 0))
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

static void Cmd_endselectionscript(void)
{
    *(gBattlerAttacker + gBattleStruct->selectionScriptFinished) = TRUE;
}

#ifdef PORTABLE
#define SAFE_BtlController_EmitBattleAnimation(bufferId, animationId) BtlController_EmitBattleAnimation(bufferId, animationId, argumentPtr != NULL ? *argumentPtr : 0)
#else
#define SAFE_BtlController_EmitBattleAnimation(bufferId, animationId) BtlController_EmitBattleAnimation(bufferId, animationId, *argumentPtr)
#endif
static void Cmd_playanimation(void)
{
    const u16 *argumentPtr;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
    argumentPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT);

    if (gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_STATS_CHANGE
     || gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_SNATCH_MOVE
     || gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_SUBSTITUTE_FADE
     || gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_MP_GIMMICK)   // Moemon Kai: it changes the picture
    {
        SAFE_BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT]);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else if (gHitMarker & HITMARKER_NO_ANIMATIONS)
    {
        BattleScriptPush(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR);
        gBattlescriptCurrInstr = BattleScript_Pausex20;
    }
    else if (gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_RAIN_CONTINUES
          || gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_SUN_CONTINUES
          || gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_SANDSTORM_CONTINUES
          || gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT] == B_ANIM_HAIL_CONTINUES)
    {
        SAFE_BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT]);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else if (gStatuses3[gActiveBattler] & STATUS3_SEMI_INVULNERABLE)
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        SAFE_BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, gBattlescriptCurrInstr[DSIZE8BIT + DSIZE8BIT]);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
}

// Same as playanimation, except it takes a pointer to some animation id, instead of taking the value directly
static void Cmd_playanimation_var(void)
{
    const u16 *argumentPtr;
    const u8 *animationIdPtr;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);
    animationIdPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    argumentPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT + DSIZEPTR);
#ifdef PORTABLE
    if (animationIdPtr != NULL && (
       *animationIdPtr == B_ANIM_STATS_CHANGE
    || *animationIdPtr == B_ANIM_SNATCH_MOVE
    || *animationIdPtr == B_ANIM_SUBSTITUTE_FADE))
#else
    if (*animationIdPtr == B_ANIM_STATS_CHANGE
     || *animationIdPtr == B_ANIM_SNATCH_MOVE
     || *animationIdPtr == B_ANIM_SUBSTITUTE_FADE)
#endif
    {
        SAFE_BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, *animationIdPtr);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZEPTR;
    }
    else if (gHitMarker & HITMARKER_NO_ANIMATIONS)
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZEPTR;
    }
#ifdef PORTABLE
    else if (animationIdPtr != NULL && (
             *animationIdPtr == B_ANIM_RAIN_CONTINUES
          || *animationIdPtr == B_ANIM_SUN_CONTINUES
          || *animationIdPtr == B_ANIM_SANDSTORM_CONTINUES
          || *animationIdPtr == B_ANIM_HAIL_CONTINUES))
#else
    else if (*animationIdPtr == B_ANIM_RAIN_CONTINUES
          || *animationIdPtr == B_ANIM_SUN_CONTINUES
          || *animationIdPtr == B_ANIM_SANDSTORM_CONTINUES
          || *animationIdPtr == B_ANIM_HAIL_CONTINUES)
#endif
    {
        SAFE_BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, *animationIdPtr);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZEPTR;
    }
    else if (gStatuses3[gActiveBattler] & STATUS3_SEMI_INVULNERABLE)
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZEPTR;
    }
    else
    {
        SAFE_BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, *animationIdPtr);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR + DSIZEPTR;
    }
}
#undef SAFE_BtlController_EmitBattleAnimation

static void Cmd_setgraphicalstatchangevalues(void)
{
    u8 value = 0;
    switch (GET_STAT_BUFF_VALUE2(gBattleScripting.statChanger))
    {
    case SET_STAT_BUFF_VALUE(1): // +1
        value = STAT_ANIM_PLUS1 + 1;
        break;
    case SET_STAT_BUFF_VALUE(2): // +2
        value = STAT_ANIM_PLUS2 + 1;
        break;
    case SET_STAT_BUFF_VALUE(1) | STAT_BUFF_NEGATIVE: // -1
        value = STAT_ANIM_MINUS1 + 1;
        break;
    case SET_STAT_BUFF_VALUE(2) | STAT_BUFF_NEGATIVE: // -2
        value = STAT_ANIM_MINUS2 + 1;
        break;
    }
    gBattleScripting.animArg1 = GET_STAT_BUFF_ID(gBattleScripting.statChanger) + value - 1;
    gBattleScripting.animArg2 = 0;
    gBattlescriptCurrInstr++;
}

static void Cmd_playstatchangeanimation(void)
{
    u32 currStat = 0;
    u16 statAnimId = 0;
    s32 changeableStatsCount = 0;
    u8 statsToCheck = 0;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    statsToCheck = gBattlescriptCurrInstr[2];

    if (gBattlescriptCurrInstr[3] & STAT_CHANGE_NEGATIVE) // goes down
    {
        s16 startingStatAnimId;
        if (gBattlescriptCurrInstr[3] & STAT_CHANGE_BY_TWO)
            startingStatAnimId = STAT_ANIM_MINUS2;
        else
            startingStatAnimId = STAT_ANIM_MINUS1;

        while (statsToCheck != 0)
        {
            if (statsToCheck & 1)
            {
                if (gBattlescriptCurrInstr[3] & STAT_CHANGE_CANT_PREVENT)
                {
                    if (gBattleMons[gActiveBattler].statStages[currStat] > MIN_STAT_STAGE)
                    {
                        statAnimId = startingStatAnimId + currStat;
                        changeableStatsCount++;
                    }
                }
                else if (!gSideTimers[GET_BATTLER_SIDE(gActiveBattler)].mistTimer
                        && gBattleMons[gActiveBattler].ability != ABILITY_CLEAR_BODY
                        && gBattleMons[gActiveBattler].ability != ABILITY_WHITE_SMOKE
                        && !(gBattleMons[gActiveBattler].ability == ABILITY_KEEN_EYE && currStat == STAT_ACC)
                        && !(gBattleMons[gActiveBattler].ability == ABILITY_HYPER_CUTTER && currStat == STAT_ATK))
                {
                    if (gBattleMons[gActiveBattler].statStages[currStat] > MIN_STAT_STAGE)
                    {
                        statAnimId = startingStatAnimId + currStat;
                        changeableStatsCount++;
                    }
                }
            }
            statsToCheck >>= 1, currStat++;
        }

        if (changeableStatsCount > 1) // more than one stat, so the color is gray
        {
            if (gBattlescriptCurrInstr[3] & STAT_CHANGE_BY_TWO)
                statAnimId = STAT_ANIM_MULTIPLE_MINUS2;
            else
                statAnimId = STAT_ANIM_MULTIPLE_MINUS1;
        }
    }
    else // goes up
    {
        s16 startingStatAnimId;
        if (gBattlescriptCurrInstr[3] & STAT_CHANGE_BY_TWO)
            startingStatAnimId = STAT_ANIM_PLUS2;
        else
            startingStatAnimId = STAT_ANIM_PLUS1;

        while (statsToCheck != 0)
        {
            if (statsToCheck & 1 && gBattleMons[gActiveBattler].statStages[currStat] < MAX_STAT_STAGE)
            {
                statAnimId = startingStatAnimId + currStat;
                changeableStatsCount++;
            }
            statsToCheck >>= 1, currStat++;
        }

        if (changeableStatsCount > 1) // more than one stat, so the color is gray
        {
            if (gBattlescriptCurrInstr[3] & STAT_CHANGE_BY_TWO)
                statAnimId = STAT_ANIM_MULTIPLE_PLUS2;
            else
                statAnimId = STAT_ANIM_MULTIPLE_PLUS1;
        }
    }

    if (gBattlescriptCurrInstr[3] & STAT_CHANGE_MULTIPLE_STATS && changeableStatsCount < 2)
    {
        gBattlescriptCurrInstr += 4;
    }
    else if (changeableStatsCount != 0 && !gBattleScripting.statAnimPlayed)
    {
        BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, B_ANIM_STATS_CHANGE, statAnimId);
        MarkBattlerForControllerExec(gActiveBattler);
        if (gBattlescriptCurrInstr[3] & STAT_CHANGE_MULTIPLE_STATS && changeableStatsCount > 1)
            gBattleScripting.statAnimPlayed = TRUE;
        gBattlescriptCurrInstr += 4;
    }
    else
    {
        gBattlescriptCurrInstr += 4;
    }
}

// Moemon Co-op: Triple Battle spread moves hit up to three foes. gMpSpreadDone holds
// the targets already hit by this use of the move (reset at its first target).
u8 gMpSpreadDone;
static u8 MpNextSpreadTarget(void)
{
    u8 b, side = GetBattlerSide(gBattlerTarget);
    if (!(gHitMarker & HITMARKER_NO_ATTACKSTRING))
        gMpSpreadDone = 0;
    gMpSpreadDone |= gBitTable[gBattlerTarget];
    for (b = 0; b < gBattlersCount; b++)
    {
        if (GetBattlerSide(b) != side || (gMpSpreadDone & gBitTable[b]) || (gAbsentBattlerFlags & gBitTable[b])
         || gBattleMons[b].hp == 0)
            continue;
        gMpSpreadDone |= gBitTable[b];
        return b;
    }
    gMpSpreadDone = 0;
    return MAX_BATTLERS_COUNT;
}

// Moemon Kai: a move that hits everyone but the user (DISCHARGE, LAVA PLUME, SLUDGE WAVE, BOOMBURST, BULLDOZE...):
// the next battler it hasn't hit, the foes first, then the user's side; MAX_BATTLERS_COUNT when every one is done.
// Gen 3's own (EARTHQUAKE, MAGNITUDE, EXPLOSION, TEETER DANCE) go round their targets in their own scripts
static bool8 MpHitsAllOwnLoop(u16 effect)
{
    if (gCurrentMove == MOVE_MISTY_EXPLOSION)   // (EXPLOSION's script: data/battle_scripts_gen58.inc)
        return TRUE;
    return effect == EFFECT_EARTHQUAKE || effect == EFFECT_MAGNITUDE || effect == EFFECT_EXPLOSION
        || effect == EFFECT_TEETER_DANCE;
}

static u8 MpNextAllTarget(void)
{
    u8 b, pass, foe = GetBattlerSide(gBattlerAttacker) ^ 1;
    if (!(gHitMarker & HITMARKER_NO_ATTACKSTRING))
        gMpSpreadDone = gBitTable[gBattlerAttacker];
    gMpSpreadDone |= gBitTable[gBattlerTarget];
    for (pass = 0; pass < 2; pass++)
        for (b = 0; b < gBattlersCount; b++)
        {
            if ((GetBattlerSide(b) == foe) != (pass == 0) || (gMpSpreadDone & gBitTable[b])
             || (gAbsentBattlerFlags & gBitTable[b]) || gBattleMons[b].hp == 0)
                continue;
            gMpSpreadDone |= gBitTable[b];
            return b;
        }
    gMpSpreadDone = 0;
    return MAX_BATTLERS_COUNT;
}

static void Cmd_moveend(void)
{
    s32 i;
    bool32 effect = FALSE;
    u8 moveType = 0;
    u8 holdEffectAtk = 0;
    u16 *choicedMoveAtk = NULL;
    u8 endMode, endState;
    u16 originallyUsedMove;

    if (gChosenMove == MOVE_UNAVAILABLE)
        originallyUsedMove = MOVE_NONE;
    else
        originallyUsedMove = gChosenMove;

    endMode = gBattlescriptCurrInstr[1];
    endState = gBattlescriptCurrInstr[2];

    if (gBattleMons[gBattlerAttacker].item == ITEM_ENIGMA_BERRY)
        holdEffectAtk = gEnigmaBerries[gBattlerAttacker].holdEffect;
    else
        holdEffectAtk = GetItemHoldEffect(gBattleMons[gBattlerAttacker].item);

    choicedMoveAtk = &gBattleStruct->choicedMove[gBattlerAttacker];
    GET_MOVE_TYPE(gCurrentMove, moveType);

    do
    {
        switch (gBattleScripting.moveendState)
        {
        case MOVEEND_RAGE: // rage check
            if (gBattleMons[gBattlerTarget].status2 & STATUS2_RAGE
                && gBattleMons[gBattlerTarget].hp != 0
                && gBattlerAttacker != gBattlerTarget
                && GetBattlerSide(gBattlerAttacker) != GetBattlerSide(gBattlerTarget)
                && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT)
                && TARGET_TURN_DAMAGED
                && gBattleMoves[gCurrentMove].power != 0
                && gBattleMons[gBattlerTarget].statStages[STAT_ATK] < MAX_STAT_STAGE)
            {
                gBattleMons[gBattlerTarget].statStages[STAT_ATK]++;
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_RageIsBuilding;
                effect = TRUE;
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_DEFROST: // defrosting check
            if (gBattleMons[gBattlerTarget].status1 & STATUS1_FREEZE
                && gBattleMons[gBattlerTarget].hp != 0
                && gBattlerAttacker != gBattlerTarget
                && gSpecialStatuses[gBattlerTarget].specialDmg
                && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT)
                && moveType == TYPE_FIRE)
            {
                gBattleMons[gBattlerTarget].status1 &= ~STATUS1_FREEZE;
                gActiveBattler = gBattlerTarget;
                BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, sizeof(gBattleMons[gBattlerTarget].status1), &gBattleMons[gBattlerTarget].status1);
                MarkBattlerForControllerExec(gActiveBattler);
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_DefrostedViaFireMove;
                effect = TRUE;
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_SYNCHRONIZE_TARGET: // target synchronize
            if (AbilityBattleEffects(ABILITYEFFECT_SYNCHRONIZE, gBattlerTarget, 0, 0, 0))
                effect = TRUE;
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_ON_DAMAGE_ABILITIES: // Such as abilities activating on contact (Effect Spore, Rough Skin, etc.).
            if (AbilityBattleEffects(ABILITYEFFECT_ON_DAMAGE, gBattlerTarget, 0, 0, 0))
                effect = TRUE;
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_IMMUNITY_ABILITIES: // status immunities
            if (AbilityBattleEffects(ABILITYEFFECT_IMMUNITY, 0, 0, 0, 0))
                effect = TRUE; // it loops through all battlers, so we increment after its done with all battlers
            else
                gBattleScripting.moveendState++;
            break;
        case MOVEEND_SYNCHRONIZE_ATTACKER: // attacker synchronize
            if (AbilityBattleEffects(ABILITYEFFECT_ATK_SYNCHRONIZE, gBattlerAttacker, 0, 0, 0))
                effect = TRUE;
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_CHOICE_MOVE: // update choice band move
            if (gHitMarker & HITMARKER_OBEYS
             && MP_IS_CHOICE_ITEM(holdEffectAtk)
             && gChosenMove != MOVE_STRUGGLE
             && (*choicedMoveAtk == MOVE_NONE || *choicedMoveAtk == MOVE_UNAVAILABLE))
            {
                if (gChosenMove == MOVE_BATON_PASS && !(gMoveResultFlags & MOVE_RESULT_FAILED))
                {
                    gBattleScripting.moveendState++;
                    break;
                }
                *choicedMoveAtk = gChosenMove;
            }
            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                if (gBattleMons[gBattlerAttacker].moves[i] == *choicedMoveAtk)
                    break;
            }
            if (i == MAX_MON_MOVES)
                *choicedMoveAtk = MOVE_NONE;
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_CHANGED_ITEMS: // changed held items
            for (i = 0; i < gBattlersCount; i++)
            {
                u16 *changedItem = &gBattleStruct->changedItems[i];
                if (*changedItem != ITEM_NONE)
                {
                    gBattleMons[i].item = *changedItem;
                    *changedItem = ITEM_NONE;
                }
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_ITEM_EFFECTS_ALL: // item effects for all battlers
            if (ItemBattleEffects(ITEMEFFECT_MOVE_END, 0, FALSE))
                effect = TRUE;
            else
                gBattleScripting.moveendState++;
            break;
        case MOVEEND_KINGSROCK_SHELLBELL: // king's rock and shell bell
        {
            const u8 *gen4 = MP_Gen4_MoveEnd();   // Moemon Kai: FOCUS SASH, ANGER POINT, AFTERMATH, LIFE ORB
            if (gen4 != NULL)
            {
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = gen4;
                return;
            }
        }
            if (ItemBattleEffects(ITEMEFFECT_KINGSROCK_SHELLBELL, 0, FALSE))
                effect = TRUE;
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_ATTACKER_INVISIBLE: // make attacker sprite invisible
            if (gStatuses3[gBattlerAttacker] & (STATUS3_SEMI_INVULNERABLE)
                && gHitMarker & HITMARKER_NO_ANIMATIONS)
            {
                gActiveBattler = gBattlerAttacker;
                BtlController_EmitSpriteInvisibility(B_COMM_TO_CONTROLLER, TRUE);
                MarkBattlerForControllerExec(gActiveBattler);
                gBattleScripting.moveendState++;
                return;
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_ATTACKER_VISIBLE: // make attacker sprite visible
            if (gMoveResultFlags & MOVE_RESULT_NO_EFFECT
                || !(gStatuses3[gBattlerAttacker] & (STATUS3_SEMI_INVULNERABLE))
                || WasUnableToUseMove(gBattlerAttacker))
            {
                gActiveBattler = gBattlerAttacker;
                BtlController_EmitSpriteInvisibility(B_COMM_TO_CONTROLLER, FALSE);
                MarkBattlerForControllerExec(gActiveBattler);
                gStatuses3[gBattlerAttacker] &= ~STATUS3_SEMI_INVULNERABLE;
                gSpecialStatuses[gBattlerAttacker].restoredBattlerSprite = 1;
                gBattleScripting.moveendState++;
                return;
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_TARGET_VISIBLE: // make target sprite visible
            if (!gSpecialStatuses[gBattlerTarget].restoredBattlerSprite && gBattlerTarget < gBattlersCount
                && !(gStatuses3[gBattlerTarget] & STATUS3_SEMI_INVULNERABLE))
            {
                gActiveBattler = gBattlerTarget;
                BtlController_EmitSpriteInvisibility(B_COMM_TO_CONTROLLER, FALSE);
                MarkBattlerForControllerExec(gActiveBattler);
                gStatuses3[gBattlerTarget] &= ~STATUS3_SEMI_INVULNERABLE;
                gBattleScripting.moveendState++;
                return;
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_SUBSTITUTE: // update substitute
            for (i = 0; i < gBattlersCount; i++)
            {
                if (gDisableStructs[i].substituteHP == 0)
                    gBattleMons[i].status2 &= ~STATUS2_SUBSTITUTE;
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_UPDATE_LAST_MOVES:
            if (gHitMarker & HITMARKER_SWAP_ATTACKER_TARGET)
            {
                gActiveBattler = gBattlerAttacker;
                gBattlerAttacker = gBattlerTarget;
                gBattlerTarget = gActiveBattler;
                gHitMarker &= ~HITMARKER_SWAP_ATTACKER_TARGET;
            }
            if (gHitMarker & HITMARKER_ATTACKSTRING_PRINTED)
            {
                gLastPrintedMoves[gBattlerAttacker] = gChosenMove;
            }
            if (!(gAbsentBattlerFlags & gBitTable[gBattlerAttacker])
                && !(gBattleStruct->absentBattlerFlags & gBitTable[gBattlerAttacker])
                && gBattleMoves[originallyUsedMove].effect != EFFECT_BATON_PASS)
            {
                if (gHitMarker & HITMARKER_OBEYS)
                {
                    gLastMoves[gBattlerAttacker] = gChosenMove;
                    gLastResultingMoves[gBattlerAttacker] = gCurrentMove;
                }
                else
                {
                    gLastMoves[gBattlerAttacker] = MOVE_UNAVAILABLE;
                    gLastResultingMoves[gBattlerAttacker] = MOVE_UNAVAILABLE;
                }

                if (!(gBattlerFaintMarks & gBitTable[gBattlerTarget]))
                    gLastHitBy[gBattlerTarget] = gBattlerAttacker;

                if (gHitMarker & HITMARKER_OBEYS && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
                {
                    if (gChosenMove == MOVE_UNAVAILABLE)
                    {
                        gLastLandedMoves[gBattlerTarget] = gChosenMove;
                    }
                    else
                    {
                        gLastLandedMoves[gBattlerTarget] = gCurrentMove;
                        GET_MOVE_TYPE(gCurrentMove, gLastHitByType[gBattlerTarget]);
                    }
                }
                else
                {
                    gLastLandedMoves[gBattlerTarget] = MOVE_UNAVAILABLE;
                }
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_MIRROR_MOVE: // mirror move
            if (!(gAbsentBattlerFlags & gBitTable[gBattlerAttacker])
                && !(gBattleStruct->absentBattlerFlags & gBitTable[gBattlerAttacker])
                && gBattleMoves[originallyUsedMove].flags & FLAG_MIRROR_MOVE_AFFECTED
                && gHitMarker & HITMARKER_OBEYS
                && gBattlerAttacker != gBattlerTarget
                && !(gBattlerFaintMarks & gBitTable[gBattlerTarget])
                && !(gMoveResultFlags & MOVE_RESULT_NO_EFFECT))
            {
                u8 target, attacker;

                *(gBattleStruct->lastTakenMove + gBattlerTarget * 2 + 0) = gChosenMove;
                *(gBattleStruct->lastTakenMove + gBattlerTarget * 2 + 1) = gChosenMove >> 8;

                target = gBattlerTarget;
                attacker = gBattlerAttacker;
                *(attacker * 2 + target * LAST_TAKEN_MOVE_FROM_STRIDE + (u8 *)(gBattleStruct->lastTakenMoveFrom) + 0) = gChosenMove;

                target = gBattlerTarget;
                attacker = gBattlerAttacker;
                *(attacker * 2 + target * LAST_TAKEN_MOVE_FROM_STRIDE + (u8 *)(gBattleStruct->lastTakenMoveFrom) + 1) = gChosenMove >> 8;
            }
            gBattleScripting.moveendState++;
            break;
        case MOVEEND_NEXT_TARGET: // For moves hitting two opposing Pokémon.
            // Moemon Kai: everyone but the user (MOVE_TARGET_FOES_AND_ALLY) when the move's script doesn't go round
            // them itself: the next one not hit yet (MpNextAllTarget), in Double and Triple Battles alike
            if (!(gHitMarker & HITMARKER_UNABLE_TO_USE_MOVE) && gBattleTypeFlags & BATTLE_TYPE_DOUBLE
                && !gProtectStructs[gBattlerAttacker].chargingTurn
                && gBattleMoves[gCurrentMove].target == MOVE_TARGET_FOES_AND_ALLY
                && !MpHitsAllOwnLoop(gBattleMoves[gCurrentMove].effect)
                && (!(gHitMarker & HITMARKER_NO_ATTACKSTRING) || gMpSpreadDone != 0))
            {
                u8 battler = MpNextAllTarget();
                if (battler < gBattlersCount)
                {
                    MPNet_Log("battle: move %u goes on to battler %u", gCurrentMove, battler);
                    gBattlerTarget = battler;
                    gHitMarker |= HITMARKER_NO_ATTACKSTRING;
                    gBattleScripting.moveendState = 0;
                    MoveValuesCleanUp();
                    BattleScriptPush(gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect]);
                    gBattlescriptCurrInstr = BattleScript_FlushMessageBox;
                    return;
                }
                gHitMarker |= HITMARKER_NO_ATTACKSTRING;
            }
            // (Moemon Co-op: a Triple Battle goes on to every foe not hit yet, MpNextSpreadTarget)
            if (!(gHitMarker & HITMARKER_UNABLE_TO_USE_MOVE) && gBattleTypeFlags & BATTLE_TYPE_DOUBLE
                && !gProtectStructs[gBattlerAttacker].chargingTurn && gBattleMoves[gCurrentMove].target == MOVE_TARGET_BOTH
                && (!(gHitMarker & HITMARKER_NO_ATTACKSTRING) || (IS_TRIPLE_BATTLE() && gMpSpreadDone != 0)))
            {
                u8 battler = IS_TRIPLE_BATTLE() ? MpNextSpreadTarget() : GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(gBattlerTarget)));
                if (battler < gBattlersCount && gBattleMons[battler].hp != 0)
                {
                    MPNet_Log("battle: move %u goes on to battler %u", gCurrentMove, battler);
                    gBattlerTarget = battler;
                    gHitMarker |= HITMARKER_NO_ATTACKSTRING;
                    gBattleScripting.moveendState = 0;
                    MoveValuesCleanUp();
                    BattleScriptPush(gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect]);
                    gBattlescriptCurrInstr = BattleScript_FlushMessageBox;
                    return;
                }
                else
                {
                    gHitMarker |= HITMARKER_NO_ATTACKSTRING;
                }
            }
            gBattleScripting.moveendState++;
            // Moemon Co-op: every target is done: a spread move's hits, all at once
            if (sMpSpread.active && sMpSpread.recMask)
            {
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_MpSpreadFlush;
                effect = TRUE;
                break;
            }
            // Moemon Co-op: every target is done: a spread stat move's changes, together
            if (gMpStatGroupMask | gMpStatGroupFailMask)
            {
                BattleScriptPushCursor();
                gBattlescriptCurrInstr = BattleScript_MpStatGroupShow;
                effect = TRUE;
            }
            break;
        case MOVEEND_COUNT:
            break;
        }

        if (endMode == 1 && effect == FALSE)
            gBattleScripting.moveendState = MOVEEND_COUNT;
        if (endMode == 2 && endState == gBattleScripting.moveendState)
            gBattleScripting.moveendState = MOVEEND_COUNT;

    } while (gBattleScripting.moveendState != MOVEEND_COUNT && effect == FALSE);

    if (gBattleScripting.moveendState == MOVEEND_COUNT && effect == FALSE)
        gBattlescriptCurrInstr += 3;
}

static void Cmd_typecalc2(void)
{
    u8 flags = 0;
    s32 i = 0;
    u8 moveType = gBattleMoves[gCurrentMove].type;

    if (gBattleMons[gBattlerTarget].ability == ABILITY_LEVITATE && moveType == TYPE_GROUND)
    {
        gLastUsedAbility = gBattleMons[gBattlerTarget].ability;
        gMoveResultFlags |= (MOVE_RESULT_MISSED | MOVE_RESULT_DOESNT_AFFECT_FOE);
        gLastLandedMoves[gBattlerTarget] = 0;
        gBattleCommunication[MISS_TYPE] = B_MSG_GROUND_MISS;
        RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
    }
    else
    {
        while (TYPE_EFFECT_ATK_TYPE(i) != TYPE_ENDTABLE)
        {
            if (TYPE_EFFECT_ATK_TYPE(i) == TYPE_FORESIGHT)
            {
                if (gBattleMons[gBattlerTarget].status2 & STATUS2_FORESIGHT)
                {
                    break;
                }
                else
                {
                    i += 3;
                    continue;
                }
            }

            if (TYPE_EFFECT_ATK_TYPE(i) == moveType)
            {
                // check type1
                if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[0])
                {
                    if (TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NO_EFFECT)
                    {
                        gMoveResultFlags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
                        break;
                    }
                    if (TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NOT_EFFECTIVE)
                    {
                        flags |= MOVE_RESULT_NOT_VERY_EFFECTIVE;
                    }
                    if (TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_SUPER_EFFECTIVE)
                    {
                        flags |= MOVE_RESULT_SUPER_EFFECTIVE;
                    }
                }
                // check type2
                if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[1])
                {
                    if (gBattleMons[gBattlerTarget].types[0] != gBattleMons[gBattlerTarget].types[1]
                        && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NO_EFFECT)
                    {
                        gMoveResultFlags |= MOVE_RESULT_DOESNT_AFFECT_FOE;
                        break;
                    }
                    if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[1]
                        && gBattleMons[gBattlerTarget].types[0] != gBattleMons[gBattlerTarget].types[1]
                        && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_NOT_EFFECTIVE)
                    {
                        flags |= MOVE_RESULT_NOT_VERY_EFFECTIVE;
                    }
                    if (TYPE_EFFECT_DEF_TYPE(i) == gBattleMons[gBattlerTarget].types[1]
                        && gBattleMons[gBattlerTarget].types[0] != gBattleMons[gBattlerTarget].types[1]
                        && TYPE_EFFECT_MULTIPLIER(i) == TYPE_MUL_SUPER_EFFECTIVE)
                    {
                        flags |= MOVE_RESULT_SUPER_EFFECTIVE;
                    }
                }
            }
            i += 3;
        }
    }

    if (gBattleMons[gBattlerTarget].ability == ABILITY_WONDER_GUARD
        && !(flags & MOVE_RESULT_NO_EFFECT)
        && AttacksThisTurn(gBattlerAttacker, gCurrentMove) == 2
        && (!(flags & MOVE_RESULT_SUPER_EFFECTIVE) || ((flags & (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)) == (MOVE_RESULT_SUPER_EFFECTIVE | MOVE_RESULT_NOT_VERY_EFFECTIVE)))
        && gBattleMoves[gCurrentMove].power)
    {
        gLastUsedAbility = ABILITY_WONDER_GUARD;
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gLastLandedMoves[gBattlerTarget] = 0;
        gBattleCommunication[MISS_TYPE] = B_MSG_AVOIDED_DMG;
        RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
    }
    if (gMoveResultFlags & MOVE_RESULT_DOESNT_AFFECT_FOE)
        gProtectStructs[gBattlerAttacker].targetNotAffected = 1;

    gBattlescriptCurrInstr++;
}

static void Cmd_returnatktoball(void)
{
    gActiveBattler = gBattlerAttacker;
    if (!(gBattlerFaintMarks & gBitTable[gActiveBattler]))
    {
        BtlController_EmitReturnMonToBall(B_COMM_TO_CONTROLLER, FALSE);
        MarkBattlerForControllerExec(gActiveBattler);
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_getswitchedmondata(void)
{
    if (gBattleControllerExecFlags)
        return;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    gBattlerPartyIndexes[gActiveBattler] = *(gBattleStruct->monToSwitchIntoId + gActiveBattler);

    BtlController_EmitGetMonData(B_COMM_TO_CONTROLLER, REQUEST_ALL_BATTLE, gBitTable[gBattlerPartyIndexes[gActiveBattler]]);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_switchindataupdate(void)
{
    struct BattlePokemon oldData;
    s32 i;
    u8 *monData;

    if (gBattleControllerExecFlags)
        return;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    oldData = gBattleMons[gActiveBattler];
    monData = (u8 *)(&gBattleMons[gActiveBattler]);

    for (i = 0; i < sizeof(struct BattlePokemon); i++)
        monData[i] = gBattleBufferB[gActiveBattler][4 + i];

    gBattleMons[gActiveBattler].types[0] = gSpeciesInfo[gBattleMons[gActiveBattler].species].types[0];
    gBattleMons[gActiveBattler].types[1] = gSpeciesInfo[gBattleMons[gActiveBattler].species].types[1];
    gBattleMons[gActiveBattler].ability = GetAbilityBySpecies(gBattleMons[gActiveBattler].species, gBattleMons[gActiveBattler].abilityNum);
    MP_Form_FitBattler(gActiveBattler);   // Moemon Kai: forms (src/mp/mp_forms.c)
    MP_Gen_FitBattler(gActiveBattler);   // Moemon Kai: GENERATION

    // check knocked off item
    i = GetBattlerSide(gActiveBattler);
    if (gWishFutureKnock.knockedOffMons[i] & gBitTable[gBattlerPartyIndexes[gActiveBattler]])
    {
        gBattleMons[gActiveBattler].item = ITEM_NONE;
    }

    if (gBattleMoves[gCurrentMove].effect == EFFECT_BATON_PASS)
    {
        for (i = 0; i < NUM_BATTLE_STATS; i++)
        {
            gBattleMons[gActiveBattler].statStages[i] = oldData.statStages[i];
        }
        gBattleMons[gActiveBattler].status2 = oldData.status2;
    }

    SwitchInClearSetData();

    if (gBattleTypeFlags & BATTLE_TYPE_PALACE
        && gBattleMons[gActiveBattler].maxHP / 2 >= gBattleMons[gActiveBattler].hp
        && gBattleMons[gActiveBattler].hp != 0
        && !(gBattleMons[gActiveBattler].status1 & STATUS1_SLEEP))
    {
        gBattleStruct->palaceFlags |= gBitTable[gActiveBattler];
    }

    gBattleScripting.battler = gActiveBattler;

    PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, gActiveBattler, gBattlerPartyIndexes[gActiveBattler]);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_switchinanim(void)
{
    if (gBattleControllerExecFlags)
        return;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    if (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT
        && !(gBattleTypeFlags & (BATTLE_TYPE_LINK
                                 | BATTLE_TYPE_EREADER_TRAINER
                                 | BATTLE_TYPE_RECORDED_LINK
                                 | BATTLE_TYPE_TRAINER_HILL
                                 | BATTLE_TYPE_FRONTIER)))
        HandleSetPokedexFlag(SpeciesToNationalPokedexNum(gBattleMons[gActiveBattler].species), FLAG_SET_SEEN, gBattleMons[gActiveBattler].personality);

    gAbsentBattlerFlags &= ~(gBitTable[gActiveBattler]);

    BtlController_EmitSwitchInAnim(B_COMM_TO_CONTROLLER, gBattlerPartyIndexes[gActiveBattler], gBattlescriptCurrInstr[2]);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 3;

    if (gBattleTypeFlags & BATTLE_TYPE_ARENA)
        BattleArena_InitPoints();
}

static void Cmd_jumpifcantswitch(void)
{
    s32 i;
    s32 lastMonId;
    struct Pokemon *party;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT] & ~SWITCH_IGNORE_ESCAPE_PREVENTION);

    if (!(gBattlescriptCurrInstr[DSIZE8BIT] & SWITCH_IGNORE_ESCAPE_PREVENTION)
        && ((gBattleMons[gActiveBattler].status2 & (STATUS2_WRAPPED | STATUS2_ESCAPE_PREVENTION))
            || (gStatuses3[gActiveBattler] & STATUS3_ROOTED)))
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER)
    {
        if (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT)
            party = gEnemyParty;
        else
            party = gPlayerParty;

        lastMonId = 0;
        if (gActiveBattler & 2)
            lastMonId = MULTI_PARTY_SIZE;

        for (i = lastMonId; i < lastMonId + MULTI_PARTY_SIZE; i++)
        {
            if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE
             && !GetMonData(&party[i], MON_DATA_IS_EGG) && !MP_SEALED(party, i)
             && GetMonData(&party[i], MON_DATA_HP) != 0
             && gBattlerPartyIndexes[gActiveBattler] != i)
                break;
        }

        if (i == lastMonId + MULTI_PARTY_SIZE)
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else if (IS_TRIPLE_BATTLE())
    {
        // Moemon Co-op: Baton Pass / Roar in a triple (the player's own two, the NPC's shared pool)
        if (HasNoMonsToSwitch(gActiveBattler, PARTY_SIZE, PARTY_SIZE))
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
    {
        if (gBattleTypeFlags & BATTLE_TYPE_TOWER_LINK_MULTI)
        {
            if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
            {
                party = gPlayerParty;

                lastMonId = 0;
                if (GetLinkTrainerFlankId(GetBattlerMultiplayerId(gActiveBattler)) == TRUE)
                    lastMonId = MULTI_PARTY_SIZE;
            }
            else
            {
                party = gEnemyParty;

                if (gActiveBattler == 1)
                    lastMonId = 0;
                else
                    lastMonId = MULTI_PARTY_SIZE;
            }
        }
        else
        {
            if (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT)
                party = gEnemyParty;
            else
                party = gPlayerParty;

            lastMonId = 0;
            if (GetLinkTrainerFlankId(GetBattlerMultiplayerId(gActiveBattler)) == TRUE)
                lastMonId = MULTI_PARTY_SIZE;
        }

        for (i = lastMonId; i < lastMonId + MULTI_PARTY_SIZE; i++)
        {
            if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE
             && !GetMonData(&party[i], MON_DATA_IS_EGG) && !MP_SEALED(party, i)
             && GetMonData(&party[i], MON_DATA_HP) != 0
             && gBattlerPartyIndexes[gActiveBattler] != i)
                break;
        }

        if (i == lastMonId + MULTI_PARTY_SIZE)
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS && GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT)
    {
        party = gEnemyParty;

        lastMonId = 0;
        if (gActiveBattler == B_POSITION_OPPONENT_RIGHT)
            lastMonId = PARTY_SIZE / 2;

        for (i = lastMonId; i < lastMonId + (PARTY_SIZE / 2); i++)
        {
            if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE
             && !GetMonData(&party[i], MON_DATA_IS_EGG) && !MP_SEALED(party, i)
             && GetMonData(&party[i], MON_DATA_HP) != 0
             && gBattlerPartyIndexes[gActiveBattler] != i)
                break;
        }

        if (i == lastMonId + (PARTY_SIZE / 2))
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        u8 battlerIn1, battlerIn2;

        if (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT)
        {
            battlerIn1 = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);

            if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
                battlerIn2 = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
            else
                battlerIn2 = battlerIn1;

            party = gEnemyParty;
        }
        else
        {
            battlerIn1 = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);

            if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
                battlerIn2 = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
            else
                battlerIn2 = battlerIn1;

            party = gPlayerParty;
        }

        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&party[i], MON_DATA_HP) != 0
             && GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE
             && !GetMonData(&party[i], MON_DATA_IS_EGG) && !MP_SEALED(party, i)
             && i != gBattlerPartyIndexes[battlerIn1] && i != gBattlerPartyIndexes[battlerIn2])
                break;
        }

        if (i == PARTY_SIZE)
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
}

// Opens the party screen to choose a new Pokémon to send out.
// slotId is the Pokémon to replace.
// Note that this is not used by the Switch action, only replacing fainted Pokémon or Baton Pass
static void ChooseMonToSendOut(u8 slotId)
{
    *(gBattleStruct->battlerPartyIndexes + gActiveBattler) = gBattlerPartyIndexes[gActiveBattler];
    *(gBattleStruct->monToSwitchIntoId + gActiveBattler) = PARTY_SIZE;
    gBattleStruct->field_93 &= ~(gBitTable[gActiveBattler]);

    BtlController_EmitChoosePokemon(B_COMM_TO_CONTROLLER, PARTY_ACTION_SEND_OUT, slotId, ABILITY_NONE, gBattleStruct->battlerPartyOrders[gActiveBattler]);
    MarkBattlerForControllerExec(gActiveBattler);
}

static void Cmd_openpartyscreen(void)
{
    u32 flags;
    u8 hitmarkerFaintBits;
    u8 battler;
    const u8 *jumpPtr;

    battler = 0;
    flags = 0;
    jumpPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);

    if (gBattlescriptCurrInstr[DSIZE8BIT] == BS_FAINTED_LINK_MULTIPLE_1)
    {
        // Moemon Co-op: a triple's fainted battlers all choose at once, like a multi battle's
        if ((gBattleTypeFlags & BATTLE_TYPE_MULTI) || !(gBattleTypeFlags & BATTLE_TYPE_DOUBLE) || IS_TRIPLE_BATTLE())
        {
            // Moemon Co-op: a triple's battlers on one side can share a pool (the trainer's side): the ones that
            // fainted together choose one after another, so a battler only gets a replacement when the pool still
            // has one left after those promised to the battlers before it (else it picked past the party's end:
            // a BAD EGG came out of WATTSON's party)
            u8 promised[PARTY_SIZE + 1] = {0};
            for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            {
                if (gBattlerFaintMarks & gBitTable[gActiveBattler])
                {
                    s32 poolFirst = 0, poolLast = PARTY_SIZE;
                    u8 poolKey = 0;
                    if (IS_TRIPLE_BATTLE())
                    {
                        MP_TripleSwitchRange(gActiveBattler, &poolFirst, &poolLast);
                        poolKey = (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT) ? PARTY_SIZE : poolFirst;
                    }
                    if (HasNoMonsToSwitch(gActiveBattler, PARTY_SIZE, PARTY_SIZE)
                     || (IS_TRIPLE_BATTLE() && MP_TripleCountReplacements(gActiveBattler) <= promised[poolKey]))
                    {
                        gAbsentBattlerFlags |= gBitTable[gActiveBattler];
                        gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
                        BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                        MarkBattlerForControllerExec(gActiveBattler);
                    }
                    else if (!gSpecialStatuses[gActiveBattler].faintedHasReplacement)
                    {
                        ChooseMonToSendOut(PARTY_SIZE);
                        gSpecialStatuses[gActiveBattler].faintedHasReplacement = TRUE;
                        promised[poolKey]++;
                    }
                    else if (gBattleStruct->monToSwitchIntoId[gActiveBattler] == PARTY_SIZE)
                    {
                        promised[poolKey]++;   // asked before, still choosing: its replacement is spoken for
                    }
                }
                else
                {
                    BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
            }
        }
        else if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
        {
            bool8 hasReplacement_0, hasReplacement_1, hasReplacement_2, hasReplacement_3;

            hitmarkerFaintBits = gBattlerFaintMarks;

            if (gBitTable[0] & hitmarkerFaintBits)
            {
                gActiveBattler = 0;
                if (HasNoMonsToSwitch(gActiveBattler, PARTY_SIZE, PARTY_SIZE))
                {
                    gAbsentBattlerFlags |= gBitTable[gActiveBattler];
                    gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
                    BtlController_EmitCantSwitch(B_COMM_TO_CONTROLLER);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
                else if (!gSpecialStatuses[gActiveBattler].faintedHasReplacement)
                {
                    ChooseMonToSendOut(gBattleStruct->monToSwitchIntoId[2]);
                    gSpecialStatuses[gActiveBattler].faintedHasReplacement = TRUE;
                }
                else
                {
                    BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                    MarkBattlerForControllerExec(gActiveBattler);
                    flags |= 1;
                }
            }
            if (gBitTable[2] & hitmarkerFaintBits && !(gBitTable[0] & hitmarkerFaintBits))
            {
                gActiveBattler = 2;
                if (HasNoMonsToSwitch(gActiveBattler, PARTY_SIZE, PARTY_SIZE))
                {
                    gAbsentBattlerFlags |= gBitTable[gActiveBattler];
                    gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
                    BtlController_EmitCantSwitch(B_COMM_TO_CONTROLLER);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
                else if (!gSpecialStatuses[gActiveBattler].faintedHasReplacement)
                {
                    ChooseMonToSendOut(gBattleStruct->monToSwitchIntoId[0]);
                    gSpecialStatuses[gActiveBattler].faintedHasReplacement = TRUE;
                }
                else if (!(flags & 1))
                {
                    BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
            }
            if (gBitTable[1] & hitmarkerFaintBits)
            {
                gActiveBattler = 1;
                if (HasNoMonsToSwitch(gActiveBattler, PARTY_SIZE, PARTY_SIZE))
                {
                    gAbsentBattlerFlags |= gBitTable[gActiveBattler];
                    gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
                    BtlController_EmitCantSwitch(B_COMM_TO_CONTROLLER);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
                else if (!gSpecialStatuses[gActiveBattler].faintedHasReplacement)
                {
                    ChooseMonToSendOut(gBattleStruct->monToSwitchIntoId[3]);
                    gSpecialStatuses[gActiveBattler].faintedHasReplacement = TRUE;
                }
                else
                {
                    BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                    MarkBattlerForControllerExec(gActiveBattler);
                    flags |= 2;
                }
            }
            if (gBitTable[3] & hitmarkerFaintBits && !(gBitTable[1] & hitmarkerFaintBits))
            {
                gActiveBattler = 3;
                if (HasNoMonsToSwitch(gActiveBattler, PARTY_SIZE, PARTY_SIZE))
                {
                    gAbsentBattlerFlags |= gBitTable[gActiveBattler];
                    gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
                    BtlController_EmitCantSwitch(B_COMM_TO_CONTROLLER);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
                else if (!gSpecialStatuses[gActiveBattler].faintedHasReplacement)
                {
                    ChooseMonToSendOut(gBattleStruct->monToSwitchIntoId[1]);
                    gSpecialStatuses[gActiveBattler].faintedHasReplacement = TRUE;
                }
                else if (!(flags & 2))
                {
                    BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
            }

            hasReplacement_0 = gSpecialStatuses[0].faintedHasReplacement;
            if (!hasReplacement_0)
            {
                hasReplacement_2 = gSpecialStatuses[2].faintedHasReplacement;
                if (!hasReplacement_2 && hitmarkerFaintBits != 0)
                {
                    if (gAbsentBattlerFlags & gBitTable[0])
                        gActiveBattler = 2;
                    else
                        gActiveBattler = 0;

                    BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                    MarkBattlerForControllerExec(gActiveBattler);
                }

            }
            hasReplacement_1 = gSpecialStatuses[1].faintedHasReplacement;
            if (!hasReplacement_1)
            {
                hasReplacement_3 = gSpecialStatuses[3].faintedHasReplacement;
                if (!hasReplacement_3 && hitmarkerFaintBits != 0)
                {
                    if (gAbsentBattlerFlags & gBitTable[1])
                        gActiveBattler = 3;
                    else
                        gActiveBattler = 1;

                    BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
            }
        }
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
    }
    else if (gBattlescriptCurrInstr[DSIZE8BIT] == BS_FAINTED_LINK_MULTIPLE_2)
    {
        if (!(gBattleTypeFlags & BATTLE_TYPE_MULTI) && !IS_TRIPLE_BATTLE())
        {
            if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
            {
                hitmarkerFaintBits = gBattlerFaintMarks;
                if (gBitTable[2] & hitmarkerFaintBits && gBitTable[0] & hitmarkerFaintBits)
                {
                    gActiveBattler = 2;
                    if (HasNoMonsToSwitch(gActiveBattler, gBattleBufferB[0][1], PARTY_SIZE))
                    {
                        gAbsentBattlerFlags |= gBitTable[gActiveBattler];
                        gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
                        BtlController_EmitCantSwitch(B_COMM_TO_CONTROLLER);
                        MarkBattlerForControllerExec(gActiveBattler);
                    }
                    else if (!gSpecialStatuses[gActiveBattler].faintedHasReplacement)
                    {
                        ChooseMonToSendOut(gBattleStruct->monToSwitchIntoId[0]);
                        gSpecialStatuses[gActiveBattler].faintedHasReplacement = TRUE;
                    }
                }
                if (gBitTable[3] & hitmarkerFaintBits && hitmarkerFaintBits & gBitTable[1])
                {
                    gActiveBattler = 3;
                    if (HasNoMonsToSwitch(gActiveBattler, gBattleBufferB[1][1], PARTY_SIZE))
                    {
                        gAbsentBattlerFlags |= gBitTable[gActiveBattler];
                        gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
                        BtlController_EmitCantSwitch(B_COMM_TO_CONTROLLER);
                        MarkBattlerForControllerExec(gActiveBattler);
                    }
                    else if (!gSpecialStatuses[gActiveBattler].faintedHasReplacement)
                    {
                        ChooseMonToSendOut(gBattleStruct->monToSwitchIntoId[1]);
                        gSpecialStatuses[gActiveBattler].faintedHasReplacement = TRUE;
                    }
                }
                gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
            }
            else
            {
                // Not multi or double battle
                gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
            }
        }
        else
        {
            // Multi battle
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }

        hitmarkerFaintBits = gBattlerFaintMarks;

        gBattlerFainted = 0;
        while (!(gBitTable[gBattlerFainted] & hitmarkerFaintBits)
               && gBattlerFainted < gBattlersCount)
            gBattlerFainted++;

        if (gBattlerFainted == gBattlersCount)
            gBattlescriptCurrInstr = jumpPtr;
    }
    else
    {
        if (gBattlescriptCurrInstr[1] & PARTY_SCREEN_OPTIONAL)
            hitmarkerFaintBits = PARTY_ACTION_CHOOSE_MON; // Used here as the caseId for the EmitChoose function.
        else
            hitmarkerFaintBits = PARTY_ACTION_SEND_OUT;

        battler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT] & ~PARTY_SCREEN_OPTIONAL);
        if (gSpecialStatuses[battler].faintedHasReplacement)
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }
        else if (HasNoMonsToSwitch(battler, PARTY_SIZE, PARTY_SIZE))
        {
            gActiveBattler = battler;
            gAbsentBattlerFlags |= gBitTable[gActiveBattler];
            gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
            gBattlescriptCurrInstr = jumpPtr;
        }
        else
        {
            gActiveBattler = battler;
            *(gBattleStruct->battlerPartyIndexes + gActiveBattler) = gBattlerPartyIndexes[gActiveBattler];
            *(gBattleStruct->monToSwitchIntoId + gActiveBattler) = PARTY_SIZE;
            gBattleStruct->field_93 &= ~(gBitTable[gActiveBattler]);

            BtlController_EmitChoosePokemon(B_COMM_TO_CONTROLLER, hitmarkerFaintBits, *(gBattleStruct->monToSwitchIntoId + BATTLE_PARTNER(gActiveBattler)), ABILITY_NONE, gBattleStruct->battlerPartyOrders[gActiveBattler]);
            MarkBattlerForControllerExec(gActiveBattler);

            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;

            if (GetBattlerPosition(gActiveBattler) == B_POSITION_PLAYER_LEFT && gBattleResults.playerSwitchesCounter < 255)
                gBattleResults.playerSwitchesCounter++;

            if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
            {
                for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
                {
                    if (gActiveBattler != battler)
                    {
                        BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                        MarkBattlerForControllerExec(gActiveBattler);
                    }
                }
            }
            else
            {
                gActiveBattler = GetBattlerAtPosition(BATTLE_OPPOSITE(GetBattlerPosition(battler)));
                if (gAbsentBattlerFlags & gBitTable[gActiveBattler])
                    gActiveBattler = BATTLE_PARTNER(gActiveBattler);   // Moemon Co-op: 5 -> 1, not 7

                BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_ONLY, FALSE);
                MarkBattlerForControllerExec(gActiveBattler);
            }
        }
    }
}

static void Cmd_switchhandleorder(void)
{
    s32 i;
    if (gBattleControllerExecFlags)
        return;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    switch (gBattlescriptCurrInstr[2])
    {
    case 0:
        for (i = 0; i < gBattlersCount; i++)
        {
            if (gBattleBufferB[i][0] == CONTROLLER_CHOSENMONRETURNVALUE)
            {
                *(gBattleStruct->monToSwitchIntoId + i) = gBattleBufferB[i][1];
                if (!(gBattleStruct->field_93 & gBitTable[i]))
                {
                    RecordedBattle_SetBattlerAction(i, gBattleBufferB[i][1]);
                    gBattleStruct->field_93 |= gBitTable[i];
                }
            }
        }
        break;
    case 1:
        if (!(gBattleTypeFlags & BATTLE_TYPE_MULTI))
            SwitchPartyOrder(gActiveBattler);
        break;
    case 2:
        if (!(gBattleStruct->field_93 & gBitTable[gActiveBattler]))
        {
            RecordedBattle_SetBattlerAction(gActiveBattler, gBattleBufferB[gActiveBattler][1]);
            gBattleStruct->field_93 |= gBitTable[gActiveBattler];
        }
        // fall through
    case 3:
        gBattleCommunication[0] = gBattleBufferB[gActiveBattler][1];
        *(gBattleStruct->monToSwitchIntoId + gActiveBattler) = gBattleBufferB[gActiveBattler][1];

        if (gBattleTypeFlags & BATTLE_TYPE_LINK && gBattleTypeFlags & BATTLE_TYPE_MULTI)
        {
            *(gActiveBattler * 3 + (u8 *)(gBattleStruct->battlerPartyOrders) + 0) &= 0xF;
            *(gActiveBattler * 3 + (u8 *)(gBattleStruct->battlerPartyOrders) + 0) |= (gBattleBufferB[gActiveBattler][2] & 0xF0);
            *(gActiveBattler * 3 + (u8 *)(gBattleStruct->battlerPartyOrders) + 1) = gBattleBufferB[gActiveBattler][3];

            *((BATTLE_PARTNER(gActiveBattler)) * 3 + (u8 *)(gBattleStruct->battlerPartyOrders) + 0) &= (0xF0);
            *((BATTLE_PARTNER(gActiveBattler)) * 3 + (u8 *)(gBattleStruct->battlerPartyOrders) + 0) |= (gBattleBufferB[gActiveBattler][2] & 0xF0) >> 4;
            *((BATTLE_PARTNER(gActiveBattler)) * 3 + (u8 *)(gBattleStruct->battlerPartyOrders) + 2) = gBattleBufferB[gActiveBattler][3];
        }
        else if (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER)
        {
            SwitchPartyOrderInGameMulti(gActiveBattler, *(gBattleStruct->monToSwitchIntoId + gActiveBattler));
        }
        else
        {
            SwitchPartyOrder(gActiveBattler);
        }

        PREPARE_SPECIES_BUFFER(gBattleTextBuff1, gBattleMons[gBattlerAttacker].species)
        PREPARE_MON_NICK_BUFFER(gBattleTextBuff2, gActiveBattler, gBattleBufferB[gActiveBattler][1])

        break;
    }

    gBattlescriptCurrInstr += 3;
}

static void Cmd_switchineffects(void)
{
    s32 i;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    UpdateSentPokesToOpponentValue(gActiveBattler);

    gBattlerFaintMarks &= ~gBitTable[gActiveBattler];
    gSpecialStatuses[gActiveBattler].faintedHasReplacement = FALSE;

    // Moemon Kai: Gen 4's arrival effects (HEALING WISH, STEALTH ROCK, TOXIC SPIKES), one at a time like SPIKES
    {
        const u8 *gen4 = MP_Gen4_ArrivalEffect(gActiveBattler, gBattlescriptCurrInstr[1]);
        if (gen4 != NULL)
        {
            gBattleMons[gActiveBattler].status2 &= ~STATUS2_DESTINY_BOND;
            gHitMarker &= ~HITMARKER_DESTINYBOND;
            BattleScriptPushCursor();
            gBattlescriptCurrInstr = gen4;
            return;
        }
    }

    if (!(gSideStatuses[GetBattlerSide(gActiveBattler)] & SIDE_STATUS_SPIKES_DAMAGED)
        && (gSideStatuses[GetBattlerSide(gActiveBattler)] & SIDE_STATUS_SPIKES)
        && !IS_BATTLER_OF_TYPE(gActiveBattler, TYPE_FLYING)
        && gBattleMons[gActiveBattler].ability != ABILITY_LEVITATE)
    {
        u8 spikesDmg;

        gSideStatuses[GetBattlerSide(gActiveBattler)] |= SIDE_STATUS_SPIKES_DAMAGED;

        gBattleMons[gActiveBattler].status2 &= ~STATUS2_DESTINY_BOND;
        gHitMarker &= ~HITMARKER_DESTINYBOND;

        spikesDmg = (5 - gSideTimers[GetBattlerSide(gActiveBattler)].spikesAmount) * 2;
        gBattleMoveDamage = gBattleMons[gActiveBattler].maxHP / (spikesDmg);
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;

        gBattleScripting.battler = gActiveBattler;
        BattleScriptPushCursor();

        if (gBattlescriptCurrInstr[1] == BS_TARGET)
            gBattlescriptCurrInstr = BattleScript_SpikesOnTarget;
        else if (gBattlescriptCurrInstr[1] == BS_ATTACKER)
            gBattlescriptCurrInstr = BattleScript_SpikesOnAttacker;
        else
            gBattlescriptCurrInstr = BattleScript_SpikesOnFaintedBattler;
    }
    else
    {
        // There is a hack here to ensure the truant counter will be 0 when the battler's next turn starts.
        // The truant counter is not updated in the case where a mon switches in after a lost judgment in the battle arena.
        if (gBattleMons[gActiveBattler].ability == ABILITY_TRUANT && !gDisableStructs[gActiveBattler].truantSwitchInHack)
            gDisableStructs[gActiveBattler].truantCounter = 1;

        gDisableStructs[gActiveBattler].truantSwitchInHack = 0;

        // Moemon Kai: RUI sees an opponent's Shadow Pokémon sent in (once each: this command runs again after it)
        if (Orre_Shadow_AuraCall(gActiveBattler))
            return;
        if (!AbilityBattleEffects(ABILITYEFFECT_ON_SWITCHIN, gActiveBattler, 0, 0, 0)
            && !ItemBattleEffects(ITEMEFFECT_ON_SWITCH_IN, gActiveBattler, FALSE))
        {
            gSideStatuses[GetBattlerSide(gActiveBattler)] &= ~SIDE_STATUS_SPIKES_DAMAGED;
            MP_Gen4_ArrivalDone(gActiveBattler);   // Moemon Kai

            for (i = 0; i < gBattlersCount; i++)
            {
                if (gBattlerByTurnOrder[i] == gActiveBattler)
                    gActionsByTurnOrder[i] = B_ACTION_CANCEL_PARTNER;
            }

            for (i = 0; i < gBattlersCount; i++)
            {
                u16 *hpOnSwitchout = &gBattleStruct->hpOnSwitchout[GetBattlerSide(i)];
                *hpOnSwitchout = gBattleMons[i].hp;
            }

            if (gBattlescriptCurrInstr[1] == BS_FAINTED_LINK_MULTIPLE_1)
            {
                u32 hitmarkerFaintBits = gBattlerFaintMarks;

                gBattlerFainted++;
                while (TRUE)
                {
                    if (hitmarkerFaintBits & gBitTable[gBattlerFainted] && !(gAbsentBattlerFlags & gBitTable[gBattlerFainted]))
                        break;
                    if (gBattlerFainted >= gBattlersCount)
                        break;
                    gBattlerFainted++;
                }
            }
            gBattlescriptCurrInstr += 2;
        }
    }
}

static void Cmd_trainerslidein(void)
{
    gActiveBattler = GetBattlerAtPosition(gBattlescriptCurrInstr[1]);
    BtlController_EmitTrainerSlide(B_COMM_TO_CONTROLLER);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_playse(void)
{
    gActiveBattler = gBattlerAttacker;
    BtlController_EmitPlaySE(B_COMM_TO_CONTROLLER, T2_READ_16(gBattlescriptCurrInstr + 1));
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 3;
}

static void Cmd_fanfare(void)
{
    gActiveBattler = gBattlerAttacker;
    BtlController_EmitPlayFanfareOrBGM(B_COMM_TO_CONTROLLER, T2_READ_16(gBattlescriptCurrInstr + 1), FALSE);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 3;
}

static void Cmd_playfaintcry(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    BtlController_EmitFaintingCry(B_COMM_TO_CONTROLLER);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_endlinkbattle(void)
{
    gActiveBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    BtlController_EmitEndLinkBattle(B_COMM_TO_CONTROLLER, gBattleOutcome);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 1;
}

static void Cmd_returntoball(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    BtlController_EmitReturnMonToBall(B_COMM_TO_CONTROLLER, TRUE);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_handlelearnnewmove(void)
{
    const u8 *learnedMovePtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    const u8 *nothingToLearnPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);

    u16 learnMove = MonTryLearningNewMove(&gPlayerParty[gBattleStruct->expGetterMonId], gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR + DSIZEPTR]);
    while (learnMove == MON_ALREADY_KNOWS_MOVE)
        learnMove = MonTryLearningNewMove(&gPlayerParty[gBattleStruct->expGetterMonId], FALSE);

    if (learnMove == MOVE_NONE)
    {
        gBattlescriptCurrInstr = nothingToLearnPtr;
    }
    else if (learnMove == MON_HAS_MAX_MOVES && gMpCoopBattle)
    {
        // Moemon Co-op: nobody stops the battle to forget a move; offered afterwards
        MP_Coop_RecordLearnLater(gBattleStruct->expGetterMonId, gMoveToLearn);
        gBattlescriptCurrInstr = BattleScript_MpCoopLearnMoveLater;
    }
    else if (learnMove == MON_HAS_MAX_MOVES)
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZEPTR + DSIZE8BIT;
    }
    else
    {
        gActiveBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);

        if (gBattlerPartyIndexes[gActiveBattler] == gBattleStruct->expGetterMonId
            && !(gBattleMons[gActiveBattler].status2 & STATUS2_TRANSFORMED))
        {
            GiveMoveToBattleMon(&gBattleMons[gActiveBattler], learnMove);
        }
        if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
        {
            gActiveBattler = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
            if (gBattlerPartyIndexes[gActiveBattler] == gBattleStruct->expGetterMonId
                && !(gBattleMons[gActiveBattler].status2 & STATUS2_TRANSFORMED))
            {
                GiveMoveToBattleMon(&gBattleMons[gActiveBattler], learnMove);
            }
        }
        if (IS_TRIPLE_BATTLE())   // Moemon Co-op: the center one
        {
            gActiveBattler = GetBattlerAtPosition(B_POSITION_PLAYER_CENTER);
            if (gActiveBattler < gBattlersCount && gBattlerPartyIndexes[gActiveBattler] == gBattleStruct->expGetterMonId
                && !(gBattleMons[gActiveBattler].status2 & STATUS2_TRANSFORMED))
            {
                GiveMoveToBattleMon(&gBattleMons[gActiveBattler], learnMove);
            }
        }

        gBattlescriptCurrInstr = learnedMovePtr;
    }
}

static void Cmd_yesnoboxlearnmove(void)
{
    gActiveBattler = 0;

    switch (gBattleScripting.learnMoveState)
    {
    case 0:
        HandleBattleWindow(YESNOBOX_X_Y, 0);
        BattlePutTextOnWindow(gText_BattleYesNoChoice, B_WIN_YESNO);
        gBattleScripting.learnMoveState++;
        gBattleCommunication[CURSOR_POSITION] = 0;
        BattleCreateYesNoCursorAt(0);
        break;
    case 1:
        if (getenv("MOEMON_TEST_STRONG"))
        {
            // Moemon Kai (tests only): a test that means to win keeps its strong first move; a level up mid-battle
            // with A mashed would otherwise forget it for the new move
            gBattleScripting.learnMoveState = 5;
            break;
        }
        if (JOY_NEW(DPAD_UP) && gBattleCommunication[CURSOR_POSITION] != 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 0;
            BattleCreateYesNoCursorAt(0);
        }
        if (JOY_NEW(DPAD_DOWN) && gBattleCommunication[CURSOR_POSITION] == 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 1;
            BattleCreateYesNoCursorAt(1);
        }
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (gBattleCommunication[1] == 0)
            {
                HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
                gBattleScripting.learnMoveState++;
            }
            else
            {
                gBattleScripting.learnMoveState = 5;
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBattleScripting.learnMoveState = 5;
        }
        break;
    case 2:
        if (!gPaletteFade.active)
        {
            FreeAllWindowBuffers();
            ShowSelectMovePokemonSummaryScreen(gPlayerParty, gBattleStruct->expGetterMonId, gPlayerPartyCount - 1, ReshowBattleScreenAfterMenu, gMoveToLearn);
            gBattleScripting.learnMoveState++;
        }
        break;
    case 3:
        if (!gPaletteFade.active && gMain.callback2 == BattleMainCB2)
        {
            gBattleScripting.learnMoveState++;
        }
        break;
    case 4:
        if (!gPaletteFade.active && gMain.callback2 == BattleMainCB2)
        {
            u8 movePosition = GetMoveSlotToReplace();
            if (movePosition == MAX_MON_MOVES)
            {
                gBattleScripting.learnMoveState = 5;
            }
            else
            {
                u16 move = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_MOVE1 + movePosition);
                if (FALSE)   // Moemon Kai: HM moves can be forgotten
                {
                    PrepareStringBattle(STRINGID_HMMOVESCANTBEFORGOTTEN, gActiveBattler);
                    gBattleScripting.learnMoveState = 6;
                }
                else
                {
                    gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);

                    PREPARE_MOVE_BUFFER(gBattleTextBuff2, move)

                    RemoveMonPPBonus(&gPlayerParty[gBattleStruct->expGetterMonId], movePosition);
                    SetMonMoveSlot(&gPlayerParty[gBattleStruct->expGetterMonId], gMoveToLearn, movePosition);

                    if (gBattlerPartyIndexes[0] == gBattleStruct->expGetterMonId && MOVE_IS_PERMANENT(0, movePosition))
                    {
                        RemoveBattleMonPPBonus(&gBattleMons[0], movePosition);
                        SetBattleMonMoveSlot(&gBattleMons[0], gMoveToLearn, movePosition);
                    }
                    if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
                        && gBattlerPartyIndexes[2] == gBattleStruct->expGetterMonId
                        && MOVE_IS_PERMANENT(2, movePosition))
                    {
                        RemoveBattleMonPPBonus(&gBattleMons[2], movePosition);
                        SetBattleMonMoveSlot(&gBattleMons[2], gMoveToLearn, movePosition);
                    }
                }
            }
        }
        break;
    case 5:
        HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        break;
    case 6:
        if (gBattleControllerExecFlags == 0)
        {
            gBattleScripting.learnMoveState = 2;
        }
        break;
    }
}

static void Cmd_yesnoboxstoplearningmove(void)
{
    switch (gBattleScripting.learnMoveState)
    {
    case 0:
        HandleBattleWindow(YESNOBOX_X_Y, 0);
        BattlePutTextOnWindow(gText_BattleYesNoChoice, B_WIN_YESNO);
        gBattleScripting.learnMoveState++;
        gBattleCommunication[CURSOR_POSITION] = 0;
        BattleCreateYesNoCursorAt(0);
        break;
    case 1:
        if (JOY_NEW(DPAD_UP) && gBattleCommunication[CURSOR_POSITION] != 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 0;
            BattleCreateYesNoCursorAt(0);
        }
        if (JOY_NEW(DPAD_DOWN) && gBattleCommunication[CURSOR_POSITION] == 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 1;
            BattleCreateYesNoCursorAt(1);
        }
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);

            if (gBattleCommunication[1] != 0)
                gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
            else
                gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;

            HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
            HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);
        }
        break;
    }
}

static void Cmd_hitanimation(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    if (gMoveResultFlags & MOVE_RESULT_NO_EFFECT)
    {
        gBattlescriptCurrInstr += 2;
    }
    else if (MpSpreadHolds(gActiveBattler)
             && (!(gBattleMons[gActiveBattler].status2 & STATUS2_SUBSTITUTE) || !gDisableStructs[gActiveBattler].substituteHP
                 || (gHitMarker & HITMARKER_IGNORE_SUBSTITUTE)))
    {
        sMpSpread.hitMask |= gBitTable[gActiveBattler];   // (it flashes with the others: the flush)
        gBattlescriptCurrInstr += 2;
    }
    else if (!(gHitMarker & HITMARKER_IGNORE_SUBSTITUTE) || !(gBattleMons[gActiveBattler].status2 & STATUS2_SUBSTITUTE) || gDisableStructs[gActiveBattler].substituteHP == 0)
    {
        BtlController_EmitHitAnimation(B_COMM_TO_CONTROLLER);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += 2;
    }
    else
    {
        gBattlescriptCurrInstr += 2;
    }
}

static u32 GetTrainerMoneyToGive(u16 trainerId)
{
    u32 i = 0;
    u32 lastMonLevel = 0;
    u32 moneyReward;

    if (trainerId == TRAINER_SECRET_BASE)
    {
        moneyReward = 20 * gBattleResources->secretBase->party.levels[0] * gBattleStruct->moneyMultiplier;
    }
    else if (Orre_IsTrainer(trainerId))
    {
        moneyReward = Orre_Money(trainerId);   // Moemon Kai: Colosseum's prize (src/orre/orre_battle.c)
    }
    else if (U3D_IsTrainer(trainerId))
    {
        moneyReward = U3D_Money(trainerId);   // Moemon Kai: Black's prize (src/unova/u3d_battle.c)
    }
    else
    {
        switch (gTrainers[trainerId].partyFlags)
        {
        case 0:
            {
                const struct TrainerMonNoItemDefaultMoves *party = gTrainers[trainerId].party.NoItemDefaultMoves;
                lastMonLevel = party[gTrainers[trainerId].partySize - 1].lvl;
            }
            break;
        case F_TRAINER_PARTY_CUSTOM_MOVESET:
            {
                const struct TrainerMonNoItemCustomMoves *party = gTrainers[trainerId].party.NoItemCustomMoves;
                lastMonLevel = party[gTrainers[trainerId].partySize - 1].lvl;
            }
            break;
        case F_TRAINER_PARTY_HELD_ITEM:
            {
                const struct TrainerMonItemDefaultMoves *party = gTrainers[trainerId].party.ItemDefaultMoves;
                lastMonLevel = party[gTrainers[trainerId].partySize - 1].lvl;
            }
            break;
        case F_TRAINER_PARTY_CUSTOM_MOVESET | F_TRAINER_PARTY_HELD_ITEM:
            {
                const struct TrainerMonItemCustomMoves *party = gTrainers[trainerId].party.ItemCustomMoves;
                lastMonLevel = party[gTrainers[trainerId].partySize - 1].lvl;
            }
            break;
        }

        for (; gTrainerMoneyTable[i].classId != 0xFF; i++)
        {
            if (gTrainerMoneyTable[i].classId == gTrainers[trainerId].trainerClass)
                break;
        }

        if (gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS)
            moneyReward = 4 * lastMonLevel * gBattleStruct->moneyMultiplier * gTrainerMoneyTable[i].value;
        else if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
            moneyReward = 4 * lastMonLevel * gBattleStruct->moneyMultiplier * 2 * gTrainerMoneyTable[i].value;
        else
            moneyReward = 4 * lastMonLevel * gBattleStruct->moneyMultiplier * gTrainerMoneyTable[i].value;
    }

    return moneyReward;
}

static void Cmd_getmoneyreward(void)
{
    u32 moneyReward;
    if (U3D_Subway_InBattle())   // Moemon Kai: UNOVA's BATTLE SUBWAY pays no prize and says nothing of one (its
    {                             // "got X" line and the wait after it skipped: src/unova/u3d_subway.c)
        gBattlescriptCurrInstr += 1 + 3 + 3;
        return;
    }
    moneyReward = GetTrainerMoneyToGive(gTrainerBattleOpponent_A);
    if (gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS)
        moneyReward += GetTrainerMoneyToGive(gTrainerBattleOpponent_B);
    moneyReward = moneyReward * (100 + MP_BuddyBonusPercent()) / 100; // Moemon Co-op: buddy bonus
    {
        u32 Unova_PassPower_Apply(u8 kind, u32 v);
        moneyReward = Unova_PassPower_Apply(9, moneyReward);   // Moemon Kai: PRIZE MONEY POWER (src/unova/u3d_entralink.c)
    }

    {
        // Moemon Kai: MOM keeps a quarter while she saves (JOHTO / KANTO: mp_mombank.c); the message says so
        u32 MP_MomShare(u32 reward);
        extern bool8 gMpMomShared;
        u32 share = MP_MomShare(moneyReward);
        gMpMomShared = share != 0;
        AddMoney(&gSaveBlock1Ptr->money, moneyReward - share);
    }
    if (gMpCoopBattle)
        MP_Coop_RecordMoney(moneyReward); // the partner gets the same prize
    PREPARE_WORD_NUMBER_BUFFER(gBattleTextBuff1, 5, moneyReward);

    gBattlescriptCurrInstr++;
}

// Command is never used
static void Cmd_updatebattlermoves(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    switch (gBattleCommunication[0])
    {
    case 0:
        BtlController_EmitGetMonData(B_COMM_TO_CONTROLLER, REQUEST_ALL_BATTLE, 0);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattleCommunication[0]++;
        break;
    case 1:
         if (gBattleControllerExecFlags == 0)
         {
            s32 i;
            struct BattlePokemon *bufferPoke = (struct BattlePokemon *) &gBattleBufferB[gActiveBattler][4];
            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                gBattleMons[gActiveBattler].moves[i] = bufferPoke->moves[i];
                gBattleMons[gActiveBattler].pp[i] = bufferPoke->pp[i];
            }
            gBattlescriptCurrInstr += 2;
         }
         break;
    }
}

static void Cmd_swapattackerwithtarget(void)
{
    gActiveBattler = gBattlerAttacker;
    gBattlerAttacker = gBattlerTarget;
    gBattlerTarget = gActiveBattler;

    if (gHitMarker & HITMARKER_SWAP_ATTACKER_TARGET)
        gHitMarker &= ~HITMARKER_SWAP_ATTACKER_TARGET;
    else
        gHitMarker |= HITMARKER_SWAP_ATTACKER_TARGET;

    gBattlescriptCurrInstr++;
}

static void Cmd_incrementgamestat(void)
{
    if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
        IncrementGameStat(gBattlescriptCurrInstr[1]);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_drawpartystatussummary(void)
{
    s32 i;
    struct Pokemon *party;
    struct HpAndStatus hpStatuses[PARTY_SIZE];

    if (gBattleControllerExecFlags)
        return;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
        party = gPlayerParty;
    else
        party = gEnemyParty;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_NONE
            || GetMonData(&party[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
        {
            hpStatuses[i].hp = 0xFFFF;
            hpStatuses[i].status = 0;
        }
        else
        {
            hpStatuses[i].hp = GetMonData(&party[i], MON_DATA_HP);
            hpStatuses[i].status = GetMonData(&party[i], MON_DATA_STATUS);
        }
    }

    BtlController_EmitDrawPartyStatusSummary(B_COMM_TO_CONTROLLER, hpStatuses, 1);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_hidepartystatussummary(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    BtlController_EmitHidePartyStatusSummary(B_COMM_TO_CONTROLLER);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_jumptocalledmove(void)
{
    if (gBattlescriptCurrInstr[1])
        gCurrentMove = gCalledMove;
    else
        gChosenMove = gCurrentMove = gCalledMove;

    gBattlescriptCurrInstr = gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect];
}

static void Cmd_statusanimation(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        if (!(gStatuses3[gActiveBattler] & STATUS3_SEMI_INVULNERABLE)
            && gDisableStructs[gActiveBattler].substituteHP == 0
            && !(gHitMarker & HITMARKER_NO_ANIMATIONS))
        {
            BtlController_EmitStatusAnimation(B_COMM_TO_CONTROLLER, FALSE, gBattleMons[gActiveBattler].status1);
            MarkBattlerForControllerExec(gActiveBattler);
        }
        gBattlescriptCurrInstr += 2;
    }
}

static void Cmd_status2animation(void)
{
    u32 wantedToAnimate;

    if (gBattleControllerExecFlags == 0)
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        wantedToAnimate = T1_READ_32(gBattlescriptCurrInstr + 2);
        if (!(gStatuses3[gActiveBattler] & STATUS3_SEMI_INVULNERABLE)
            && gDisableStructs[gActiveBattler].substituteHP == 0
            && !(gHitMarker & HITMARKER_NO_ANIMATIONS))
        {
            BtlController_EmitStatusAnimation(B_COMM_TO_CONTROLLER, TRUE, gBattleMons[gActiveBattler].status2 & wantedToAnimate);
            MarkBattlerForControllerExec(gActiveBattler);
        }
        gBattlescriptCurrInstr += 6;
    }
}

static void Cmd_chosenstatusanimation(void)
{
    u32 wantedStatus;

    if (gBattleControllerExecFlags == 0)
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        wantedStatus = T1_READ_32(gBattlescriptCurrInstr + 3);
        if (!(gStatuses3[gActiveBattler] & STATUS3_SEMI_INVULNERABLE)
            && gDisableStructs[gActiveBattler].substituteHP == 0
            && !(gHitMarker & HITMARKER_NO_ANIMATIONS))
        {
            BtlController_EmitStatusAnimation(B_COMM_TO_CONTROLLER, gBattlescriptCurrInstr[2], wantedStatus);
            MarkBattlerForControllerExec(gActiveBattler);
        }
        gBattlescriptCurrInstr += 7;
    }
}

static void Cmd_yesnobox(void)
{
    switch (gBattleCommunication[0])
    {
    case 0:
        HandleBattleWindow(YESNOBOX_X_Y, 0);
        BattlePutTextOnWindow(gText_BattleYesNoChoice, B_WIN_YESNO);
        gBattleCommunication[0]++;
        gBattleCommunication[CURSOR_POSITION] = 0;
        BattleCreateYesNoCursorAt(0);
        break;
    case 1:
        if (JOY_NEW(DPAD_UP) && gBattleCommunication[CURSOR_POSITION] != 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 0;
            BattleCreateYesNoCursorAt(0);
        }
        if (JOY_NEW(DPAD_DOWN) && gBattleCommunication[CURSOR_POSITION] == 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 1;
            BattleCreateYesNoCursorAt(1);
        }
        if (JOY_NEW(B_BUTTON))
        {
            gBattleCommunication[CURSOR_POSITION] = 1;
            PlaySE(SE_SELECT);
            HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);
            gBattlescriptCurrInstr++;
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);
            gBattlescriptCurrInstr++;
        }
        break;
    }
}

static void Cmd_cancelallactions(void)
{
    s32 i;

    for (i = 0; i < gBattlersCount; i++)
        gActionsByTurnOrder[i] = B_ACTION_CANCEL_PARTNER;

    gBattlescriptCurrInstr++;
}

// The same as adjustnormaldamage, except there's no random damage multiplier.
static void Cmd_adjustsetdamage(void)
{
    u8 holdEffect, param;

    if (gBattleMons[gBattlerTarget].item == ITEM_ENIGMA_BERRY)
    {
        holdEffect = gEnigmaBerries[gBattlerTarget].holdEffect;
        param = gEnigmaBerries[gBattlerTarget].holdEffectParam;
    }
    else
    {
        holdEffect = GetItemHoldEffect(gBattleMons[gBattlerTarget].item);
        param = GetItemHoldEffectParam(gBattleMons[gBattlerTarget].item);
    }

    gPotentialItemEffectBattler = gBattlerTarget;

    if (MP_Gen4_FocusSash(gBattlerTarget))   // Moemon Kai: FOCUS SASH
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    if (holdEffect == HOLD_EFFECT_FOCUS_BAND && (Random() % 100) < param)
    {
        RecordItemEffectBattle(gBattlerTarget, holdEffect);
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    }
    if (!(gBattleMons[gBattlerTarget].status2 & STATUS2_SUBSTITUTE)
     && (gBattleMoves[gCurrentMove].effect == EFFECT_FALSE_SWIPE || gProtectStructs[gBattlerTarget].endured || gSpecialStatuses[gBattlerTarget].focusBanded)
     && gBattleMons[gBattlerTarget].hp <= gBattleMoveDamage)
    {
        gBattleMoveDamage = gBattleMons[gBattlerTarget].hp - 1;
        if (gProtectStructs[gBattlerTarget].endured)
        {
            gMoveResultFlags |= MOVE_RESULT_FOE_ENDURED;
        }
        else if (gSpecialStatuses[gBattlerTarget].focusBanded)
        {
            gMoveResultFlags |= MOVE_RESULT_FOE_HUNG_ON;
            gLastUsedItem = gBattleMons[gBattlerTarget].item;
        }
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_removeitem(void)
{
    u16 *usedHeldItem;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    usedHeldItem = &gBattleStruct->usedHeldItems[gActiveBattler];
    *usedHeldItem = gBattleMons[gActiveBattler].item;
    gBattleMons[gActiveBattler].item = ITEM_NONE;
    MP_Gen4_ItemLost(gActiveBattler);   // Moemon Kai: UNBURDEN
    MP_Gen59_AteBerry(gActiveBattler, *usedHeldItem);   // Moemon Kai: CHEEK POUCH, CUD CHEW (a BERRY's removeitem)

    BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HELDITEM_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].item), &gBattleMons[gActiveBattler].item);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_atknameinbuff1(void)
{
    PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, gBattlerAttacker, gBattlerPartyIndexes[gBattlerAttacker])

    gBattlescriptCurrInstr++;
}

static void Cmd_drawlvlupbox(void)
{
    if (gBattleScripting.drawlvlupboxState == 0)
    {
        // If the Pokémon getting exp is not in-battle then
        // slide out a banner with their name and icon on it.
        // Otherwise skip ahead.
        if (IsMonGettingExpSentOut())
            gBattleScripting.drawlvlupboxState = 3;
        else
            gBattleScripting.drawlvlupboxState = 1;
    }

    switch (gBattleScripting.drawlvlupboxState)
    {
    case 1:
        // Start level up banner
        gBattle_BG2_Y = 96;
        SetBgAttribute(2, BG_ATTR_PRIORITY, 0);
        ShowBg(2);
        InitLevelUpBanner();
        gBattleScripting.drawlvlupboxState = 2;
        break;
    case 2:
        if (!SlideInLevelUpBanner())
            gBattleScripting.drawlvlupboxState = 3;
        break;
    case 3:
        // Init level up box
        gBattle_BG1_X = 0;
        gBattle_BG1_Y = 256;
        SetBgAttribute(0, BG_ATTR_PRIORITY, 1);
        SetBgAttribute(1, BG_ATTR_PRIORITY, 0);
        ShowBg(0);
        ShowBg(1);
        HandleBattleWindow(18, 7, 29, 19, WINDOW_BG1);
        gBattleScripting.drawlvlupboxState = 4;
        break;
    case 4:
        // Draw page 1 of level up box
        DrawLevelUpWindow1();
        PutWindowTilemap(B_WIN_LEVEL_UP_BOX);
        CopyWindowToVram(B_WIN_LEVEL_UP_BOX, COPYWIN_FULL);
        gBattleScripting.drawlvlupboxState++;
        break;
    case 5:
    case 7:
        // Wait for draw after each page
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            gBattle_BG1_Y = 0;
            gBattleScripting.drawlvlupboxState++;
        }
        break;
    case 6:
        if (gMain.newKeys != 0)
        {
            // Draw page 2 of level up box
            PlaySE(SE_SELECT);
            DrawLevelUpWindow2();
            CopyWindowToVram(B_WIN_LEVEL_UP_BOX, COPYWIN_GFX);
            gBattleScripting.drawlvlupboxState++;
        }
        break;
    case 8:
        if (gMain.newKeys != 0)
        {
            // Close level up box
            PlaySE(SE_SELECT);
            HandleBattleWindow(18, 7, 29, 19, WINDOW_BG1 | WINDOW_CLEAR);
            gBattleScripting.drawlvlupboxState++;
        }
        break;
    case 9:
        if (!SlideOutLevelUpBanner())
        {
            ClearWindowTilemap(B_WIN_LEVEL_UP_BANNER);
            CopyWindowToVram(B_WIN_LEVEL_UP_BANNER, COPYWIN_MAP);

            ClearWindowTilemap(B_WIN_LEVEL_UP_BOX);
            CopyWindowToVram(B_WIN_LEVEL_UP_BOX, COPYWIN_MAP);

            SetBgAttribute(2, BG_ATTR_PRIORITY, 2);
            ShowBg(2);

            gBattleScripting.drawlvlupboxState = 10;
        }
        break;
    case 10:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            SetBgAttribute(0, BG_ATTR_PRIORITY, 0);
            SetBgAttribute(1, BG_ATTR_PRIORITY, 1);
            ShowBg(0);
            ShowBg(1);
            gBattlescriptCurrInstr++;
        }
        break;
    }
}

static void DrawLevelUpWindow1(void)
{
    u16 currStats[NUM_STATS];

    GetMonLevelUpWindowStats(&gPlayerParty[gBattleStruct->expGetterMonId], currStats);
    DrawLevelUpWindowPg1(B_WIN_LEVEL_UP_BOX, gBattleResources->beforeLvlUp->stats, currStats, TEXT_DYNAMIC_COLOR_5, TEXT_DYNAMIC_COLOR_4, TEXT_DYNAMIC_COLOR_6);
}

static void DrawLevelUpWindow2(void)
{
    u16 currStats[NUM_STATS];

    GetMonLevelUpWindowStats(&gPlayerParty[gBattleStruct->expGetterMonId], currStats);
    DrawLevelUpWindowPg2(B_WIN_LEVEL_UP_BOX, currStats, TEXT_DYNAMIC_COLOR_5, TEXT_DYNAMIC_COLOR_4, TEXT_DYNAMIC_COLOR_6);
}

static void InitLevelUpBanner(void)
{
    gBattle_BG2_Y = 0;
    gBattle_BG2_X = LEVEL_UP_BANNER_START;

    LoadPalette(sLevelUpBanner_Pal, BG_PLTT_ID(6), sizeof(sLevelUpBanner_Pal));
    CopyToWindowPixelBuffer(B_WIN_LEVEL_UP_BANNER, sLevelUpBanner_Gfx, 0, 0);
    PutWindowTilemap(B_WIN_LEVEL_UP_BANNER);
    CopyWindowToVram(B_WIN_LEVEL_UP_BANNER, COPYWIN_FULL);

    PutMonIconOnLvlUpBanner();
}

static bool8 SlideInLevelUpBanner(void)
{
    if (IsDma3ManagerBusyWithBgCopy())
        return TRUE;

    if (gBattle_BG2_X == LEVEL_UP_BANNER_END)
        return FALSE;

    if (gBattle_BG2_X == LEVEL_UP_BANNER_START)
        DrawLevelUpBannerText();

    gBattle_BG2_X += 8;
    if (gBattle_BG2_X >= LEVEL_UP_BANNER_END)
        gBattle_BG2_X = LEVEL_UP_BANNER_END;

    return (gBattle_BG2_X != LEVEL_UP_BANNER_END);
}

static void DrawLevelUpBannerText(void)
{
    u16 monLevel;
    u8 monGender;
    struct TextPrinterTemplate printerTemplate;
    u8 *txtPtr;
    uintptr_t var;

    monLevel = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_LEVEL);
    monGender = GetMonGender(&gPlayerParty[gBattleStruct->expGetterMonId]);
    GetMonNickname(&gPlayerParty[gBattleStruct->expGetterMonId], gStringVar4);

    printerTemplate.currentChar = gStringVar4;
    printerTemplate.windowId = B_WIN_LEVEL_UP_BANNER;
    printerTemplate.fontId = FONT_SMALL;
    printerTemplate.x = 32;
    printerTemplate.y = 0;
    printerTemplate.currentX = 32;
    printerTemplate.currentY = 0;
    printerTemplate.letterSpacing = 0;
    printerTemplate.lineSpacing = 0;
    printerTemplate.unk = 0;
    printerTemplate.fgColor = TEXT_COLOR_WHITE;
    printerTemplate.bgColor = TEXT_COLOR_TRANSPARENT;
    printerTemplate.shadowColor = TEXT_COLOR_DARK_GRAY;

    AddTextPrinter(&printerTemplate, TEXT_SKIP_DRAW, NULL);

    txtPtr = gStringVar4;
    *(txtPtr)++ = CHAR_EXTRA_SYMBOL;
    *(txtPtr)++ = CHAR_LV_2;

    var = (uintptr_t)(txtPtr);
    txtPtr = ConvertIntToDecimalStringN(txtPtr, monLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
    var = (uintptr_t)(txtPtr) - var;
    txtPtr = StringFill(txtPtr, CHAR_SPACER, 4 - var);

    if (monGender != MON_GENDERLESS)
    {
        if (monGender == MON_MALE)
        {
            txtPtr = WriteColorChangeControlCode(txtPtr, 0, TEXT_DYNAMIC_COLOR_3);
            txtPtr = WriteColorChangeControlCode(txtPtr, 1, TEXT_DYNAMIC_COLOR_4);
            *(txtPtr++) = CHAR_MALE;
        }
        else
        {
            txtPtr = WriteColorChangeControlCode(txtPtr, 0, TEXT_DYNAMIC_COLOR_5);
            txtPtr = WriteColorChangeControlCode(txtPtr, 1, TEXT_DYNAMIC_COLOR_6);
            *(txtPtr++) = CHAR_FEMALE;
        }
        *(txtPtr++) = EOS;
    }

    printerTemplate.y = 10;
    printerTemplate.currentY = 10;
    AddTextPrinter(&printerTemplate, TEXT_SKIP_DRAW, NULL);

    CopyWindowToVram(B_WIN_LEVEL_UP_BANNER, COPYWIN_GFX);
}

static bool8 SlideOutLevelUpBanner(void)
{
    if (gBattle_BG2_X == LEVEL_UP_BANNER_START)
        return FALSE;

    if (gBattle_BG2_X - 16 < LEVEL_UP_BANNER_START)
        gBattle_BG2_X = LEVEL_UP_BANNER_START;
    else
        gBattle_BG2_X -= 16;

    return (gBattle_BG2_X != LEVEL_UP_BANNER_START);
}

#define sDestroy data[0]
#define sXOffset data[1]

static void PutMonIconOnLvlUpBanner(void)
{
    u8 spriteId;
    const u16 *iconPal;
    struct SpriteSheet iconSheet;
    struct SpritePalette iconPalSheet;

    u16 species = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_SPECIES);
    u32 personality = GetMonData(&gPlayerParty[gBattleStruct->expGetterMonId], MON_DATA_PERSONALITY);

    const u8 *iconPtr = GetMonIconPtr(species, personality, 1);
    iconSheet.data = iconPtr;
    iconSheet.size = 0x200;
    iconSheet.tag = TAG_LVLUP_BANNER_MON_ICON;

    iconPal = GetValidMonIconPalettePtr(species);
    iconPalSheet.data = iconPal;
    iconPalSheet.tag = TAG_LVLUP_BANNER_MON_ICON;

    LoadSpriteSheet(&iconSheet);
    LoadSpritePalette(&iconPalSheet);

    spriteId = CreateSprite(&sSpriteTemplate_MonIconOnLvlUpBanner, 256, 10, 0);
    gSprites[spriteId].sDestroy = FALSE;
    gSprites[spriteId].sXOffset = gBattle_BG2_X;
}

static void SpriteCB_MonIconOnLvlUpBanner(struct Sprite *sprite)
{
    sprite->x2 = sprite->sXOffset - gBattle_BG2_X;

    if (sprite->x2 != 0)
    {
        sprite->sDestroy = TRUE;
    }
    else if (sprite->sDestroy)
    {
        DestroySprite(sprite);
        FreeSpriteTilesByTag(TAG_LVLUP_BANNER_MON_ICON);
        FreeSpritePaletteByTag(TAG_LVLUP_BANNER_MON_ICON);
    }
}

#undef sDestroy
#undef sXOffset

static bool32 IsMonGettingExpSentOut(void)
{
    if (gBattlerPartyIndexes[0] == gBattleStruct->expGetterMonId)
        return TRUE;
    if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE && gBattlerPartyIndexes[2] == gBattleStruct->expGetterMonId)
        return TRUE;

    return FALSE;
}

static void Cmd_resetsentmonsvalue(void)
{
    ResetSentPokesToOpponentValue();
    gBattlescriptCurrInstr++;
}

static void Cmd_setatktoplayer0(void)
{
    gBattlerAttacker = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    gBattlescriptCurrInstr++;
}

static void Cmd_makevisible(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    BtlController_EmitSpriteInvisibility(B_COMM_TO_CONTROLLER, FALSE);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

static void Cmd_recordlastability(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    RecordAbilityBattle(gActiveBattler, gLastUsedAbility);

#ifdef BUGFIX
    // This command occupies two bytes (one for the command id, and one for the battler id parameter).
    gBattlescriptCurrInstr += 2;
#else
    gBattlescriptCurrInstr += 1;
#endif
}

void BufferMoveToLearnIntoBattleTextBuff2(void)
{
    PREPARE_MOVE_BUFFER(gBattleTextBuff2, gMoveToLearn);
}

static void Cmd_buffermovetolearn(void)
{
    BufferMoveToLearnIntoBattleTextBuff2();
    gBattlescriptCurrInstr++;
}

static void Cmd_jumpifplayerran(void)
{
    if (TryRunFromBattle(gBattlerFainted))
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
}

static void Cmd_hpthresholds(void)
{
    u8 opposingBattler;
    s32 result;

    if (!(gBattleTypeFlags & BATTLE_TYPE_DOUBLE))
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        opposingBattler = BATTLE_OPPOSITE(gActiveBattler);

        result = gBattleMons[opposingBattler].hp * 100 / gBattleMons[opposingBattler].maxHP;
        if (result == 0)
            result = 1;

        if (result > 69 || gBattleMons[opposingBattler].hp == 0)
            gBattleStruct->hpScale = 0;
        else if (result > 39)
            gBattleStruct->hpScale = 1;
        else if (result > 9)
            gBattleStruct->hpScale = 2;
        else
            gBattleStruct->hpScale = 3;
    }

    gBattlescriptCurrInstr += 2;
}

static void Cmd_hpthresholds2(void)
{
    u8 opposingBattler;
    s32 result;
    u8 hpSwitchout;

    if (!(gBattleTypeFlags & BATTLE_TYPE_DOUBLE))
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        opposingBattler = BATTLE_OPPOSITE(gActiveBattler);
        hpSwitchout = *(gBattleStruct->hpOnSwitchout + GetBattlerSide(opposingBattler));
        result = (hpSwitchout - gBattleMons[opposingBattler].hp) * 100 / hpSwitchout;

        if (gBattleMons[opposingBattler].hp >= hpSwitchout)
            gBattleStruct->hpScale = 0;
        else if (result <= 29)
            gBattleStruct->hpScale = 1;
        else if (result <= 69)
            gBattleStruct->hpScale = 2;
        else
            gBattleStruct->hpScale = 3;
    }

    gBattlescriptCurrInstr += 2;
}

static void Cmd_useitemonopponent(void)
{
    gBattlerInMenuId = gBattlerAttacker;
    PokemonUseItemEffects(&gEnemyParty[gBattlerPartyIndexes[gBattlerAttacker]], gLastUsedItem, gBattlerPartyIndexes[gBattlerAttacker], 0, TRUE);
    gBattlescriptCurrInstr++;
}

// Moemon Co-op: a healing item one of the players used in a co-op battle
// (HandleAction_UseItem set gMpCoopItemTargetSlot). Worked out on a copy, then
// sent to both games: an active Moemon's HP goes through the health bar
// (falls through to healthbarupdate), a benched one's straight into the party.
static struct
{
    bool8 bench;
    u8 slot;
    u8 owner;
    u32 status;
} sMpItem;

// A PP item on party SLOT (COPY: the Moemon as the item leaves it): the PP into the battle and into the owner's copy,
// "...'s PP was restored."
static void MpCoopUsePpItem(u8 slot, struct Pokemon *copy)
{
    u8 i, active = MAX_BATTLERS_COUNT, owner = MAX_BATTLERS_COUNT, data[MAX_MON_MOVES + 1];
    for (i = 0; i < gBattlersCount; i++)
    {
        if (GetBattlerSide(i) != B_SIDE_PLAYER)
            continue;
        if (gBattlerPartyIndexes[i] / MP_Coop_SeatSize() == slot / MP_Coop_SeatSize())
            owner = i;
        if (gBattlerPartyIndexes[i] == slot && !(gAbsentBattlerFlags & gBitTable[i]) && gBattleMons[i].hp != 0)
            active = i;
    }
    if (owner == MAX_BATTLERS_COUNT)
        owner = GetBattlerAtPosition(slot < MULTI_PARTY_SIZE ? B_POSITION_PLAYER_LEFT : B_POSITION_PLAYER_RIGHT);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        data[i] = GetMonData(copy, MON_DATA_PP1 + i);
        SetMonData(&gPlayerParty[slot], MON_DATA_PP1 + i, &data[i]);
        if (active != MAX_BATTLERS_COUNT)
            gBattleMons[active].pp[i] = data[i];
    }
    data[MAX_MON_MOVES] = GetMonData(copy, MON_DATA_PP_BONUSES);
    PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, owner, slot);
    gBattleCommunication[MULTISTRING_CHOOSER] = 4;   // (gMpCoopItemStringIds: "...'s PP was restored.")
    MPNet_Log("co-op item %d on party slot %d: PP", gLastUsedItem, slot);
    sMpItem.slot = slot;
    sMpItem.owner = owner;
    sMpItem.status = GetMonData(&gPlayerParty[slot], MON_DATA_STATUS);
    sMpItem.bench = active == MAX_BATTLERS_COUNT;
    gActiveBattler = gBattlerTarget = sMpItem.bench ? owner : active;
    BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_PP_DATA_BATTLE, sMpItem.bench ? 1 << slot : 0, sizeof(data), data);
    MarkBattlerForControllerExec(gActiveBattler);
    if (!sMpItem.bench)
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + 3);   // (no HP bar to move)
    else
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + 3 + sizeof(void *));
}

static void MpCoopUseItem(void)
{
    u8 slot = gMpCoopItemTargetSlot < PARTY_SIZE ? gMpCoopItemTargetSlot : 0;
    struct Pokemon copy = gPlayerParty[slot];
    u16 oldHp = GetMonData(&gPlayerParty[slot], MON_DATA_HP), newHp;
    u32 oldStatus = GetMonData(&gPlayerParty[slot], MON_DATA_STATUS), newStatus;
    bool8 inBattle = gMain.inBattle;
    u8 i, active = MAX_BATTLERS_COUNT, owner = MAX_BATTLERS_COUNT;
    const u8 *effect;

    gMain.inBattle = FALSE;   // just the Moemon itself, no battle side effects
    PokemonUseItemEffects(&copy, gLastUsedItem, slot, gMpCoopItemMove, FALSE);
    gMain.inBattle = inBattle;
    newHp = GetMonData(&copy, MON_DATA_HP);
    newStatus = GetMonData(&copy, MON_DATA_STATUS);
    for (i = 0; i < MAX_MON_MOVES; i++)
        if (GetMonData(&copy, MON_DATA_PP1 + i) != GetMonData(&gPlayerParty[slot], MON_DATA_PP1 + i))
            break;
    if (i < MAX_MON_MOVES)
    {
        MpCoopUsePpItem(slot, &copy);   // (an ETHER, an ELIXIR, a LEPPA BERRY: the PP, nothing else)
        return;
    }

    for (i = 0; i < gBattlersCount; i++)
    {
        if (GetBattlerSide(i) != B_SIDE_PLAYER)
            continue;
        if (gBattlerPartyIndexes[i] / MP_Coop_SeatSize() == slot / MP_Coop_SeatSize())
            owner = i;
        if (gBattlerPartyIndexes[i] == slot && !(gAbsentBattlerFlags & gBitTable[i]) && gBattleMons[i].hp != 0)
            active = i;
    }
    if (owner == MAX_BATTLERS_COUNT)
        owner = GetBattlerAtPosition(slot < MULTI_PARTY_SIZE ? B_POSITION_PLAYER_LEFT : B_POSITION_PLAYER_RIGHT);

    if (oldHp == 0 && newHp != 0)
        gBattleCommunication[MULTISTRING_CHOOSER] = 2;
    else if (newHp != oldHp && newStatus != oldStatus)
        gBattleCommunication[MULTISTRING_CHOOSER] = 3;
    else if (newHp != oldHp)
        gBattleCommunication[MULTISTRING_CHOOSER] = 0;
    else
        gBattleCommunication[MULTISTRING_CHOOSER] = 1;
    PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, owner, slot);

    {
        MPNet_Log("co-op item %d on party slot %d: hp %d -> %d", gLastUsedItem, slot, oldHp, newHp);
    }
    sMpItem.slot = slot;
    sMpItem.owner = owner;
    sMpItem.status = newStatus;
    if (active != MAX_BATTLERS_COUNT)
    {
        sMpItem.bench = FALSE;
        gBattlerTarget = active;
        gBattleMons[active].status1 = newStatus;
        effect = gItemEffectTable[gLastUsedItem - ITEM_POTION];
        if (gLastUsedItem >= ITEM_POTION && effect != NULL && (effect[3] & ITEM3_CONFUSION))
            gBattleMons[active].status2 &= ~STATUS2_CONFUSION;
        if (!(newStatus & STATUS1_SLEEP))
            gBattleMons[active].status2 &= ~STATUS2_NIGHTMARE;
        if (newHp != oldHp)
        {
            gBattleMoveDamage = (s32)oldHp - (s32)newHp;
            gBattlescriptCurrInstr += 3 + 2 * sizeof(void *);   // health bar
        }
        else
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + 3);
        }
    }
    else
    {
        sMpItem.bench = TRUE;
        gBattlerTarget = owner;
        gActiveBattler = owner;
        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HP_BATTLE, 1 << slot, 2, &newHp);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + 3 + sizeof(void *));
    }
}

static void Cmd_various(void)
{
    u8 side;
    s32 i;

    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);

    switch (gBattlescriptCurrInstr[2])
    {
    case VARIOUS_CANCEL_MULTI_TURN_MOVES:
        CancelMultiTurnMoves(gActiveBattler);
        break;
    case VARIOUS_SET_MAGIC_COAT_TARGET:
        gBattlerAttacker = gBattlerTarget;
        side = BATTLE_OPPOSITE(GetBattlerSide(gBattlerAttacker));
        if (gSideTimers[side].followmeTimer != 0 && gBattleMons[gSideTimers[side].followmeTarget].hp != 0)
            gBattlerTarget = gSideTimers[side].followmeTarget;
        else
            gBattlerTarget = gActiveBattler;
        break;
    case VARIOUS_IS_RUNNING_IMPOSSIBLE:
        gBattleCommunication[0] = IsRunningFromBattleImpossible();
        break;
    case VARIOUS_GET_MOVE_TARGET:
        gBattlerTarget = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
        break;
    case VARIOUS_GET_BATTLER_FAINTED:
        if (gBattlerFaintMarks & gBitTable[gActiveBattler])
            gBattleCommunication[0] = TRUE;
        else
            gBattleCommunication[0] = FALSE;
        break;
    case VARIOUS_RESET_INTIMIDATE_TRACE_BITS:
        gSpecialStatuses[gActiveBattler].intimidatedMon = 0;
        gSpecialStatuses[gActiveBattler].traced = 0;
        break;
    case VARIOUS_UPDATE_CHOICE_MOVE_ON_LVL_UP:
        if (gBattlerPartyIndexes[0] == gBattleStruct->expGetterMonId || gBattlerPartyIndexes[2] == gBattleStruct->expGetterMonId)
        {
            u16 *choicedMove;

            if (gBattlerPartyIndexes[0] == gBattleStruct->expGetterMonId)
                gActiveBattler = 0;
            else
                gActiveBattler = 2;

            choicedMove = &gBattleStruct->choicedMove[gActiveBattler];

            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                if (gBattleMons[gActiveBattler].moves[i] == *choicedMove)
                    break;
            }
            if (i == MAX_MON_MOVES)
                *choicedMove = MOVE_NONE;
        }
        break;
    case VARIOUS_RESET_PLAYER_FAINTED:
        if (!(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_DOUBLE))
            && gBattleTypeFlags & BATTLE_TYPE_TRAINER
            && gBattleMons[0].hp != 0
            && gBattleMons[1].hp != 0)
        {
            gHitMarker &= ~HITMARKER_PLAYER_FAINTED;
        }
        break;
    case VARIOUS_PALACE_FLAVOR_TEXT:
        // Try and print end-of-turn Battle Palace flavor text (e.g. "A glint appears in mon's eyes")
        gBattleCommunication[0] = FALSE; // whether or not msg should be printed
        gBattleScripting.battler = gActiveBattler = gBattleCommunication[1];

        if (!(gBattleStruct->palaceFlags & gBitTable[gActiveBattler])
            && gBattleMons[gActiveBattler].maxHP / 2 >= gBattleMons[gActiveBattler].hp
            && gBattleMons[gActiveBattler].hp != 0
            && !(gBattleMons[gActiveBattler].status1 & STATUS1_SLEEP))
        {
            gBattleStruct->palaceFlags |= gBitTable[gActiveBattler];
            gBattleCommunication[0] = TRUE;
            gBattleCommunication[MULTISTRING_CHOOSER] = sBattlePalaceNatureToFlavorTextId[GetNatureFromPersonality(gBattleMons[gActiveBattler].personality)];
        }
        break;
    case VARIOUS_ARENA_JUDGMENT_WINDOW:
        i = BattleArena_ShowJudgmentWindow(&gBattleCommunication[0]);

        // BattleArena_ShowJudgmentWindow's last state was an intermediate step.
        // Return without advancing the current instruction so that it will be called again.
        if (i == ARENA_RESULT_RUNNING)
            return;

        gBattleCommunication[1] = i;
        break;
    case VARIOUS_ARENA_OPPONENT_MON_LOST:
        gBattleMons[1].hp = 0;
        gBattlerFaintMarks |= gBitTable[1];
        gBattleStruct->arenaLostOpponentMons |= gBitTable[gBattlerPartyIndexes[1]];
        gDisableStructs[1].truantSwitchInHack = 1;
        break;
    case VARIOUS_ARENA_PLAYER_MON_LOST:
        gBattleMons[0].hp = 0;
        gBattlerFaintMarks |= gBitTable[0];
        gHitMarker |= HITMARKER_PLAYER_FAINTED;
        gBattleStruct->arenaLostPlayerMons |= gBitTable[gBattlerPartyIndexes[0]];
        gDisableStructs[0].truantSwitchInHack = 1;
        break;
    case VARIOUS_ARENA_BOTH_MONS_LOST:
        gBattleMons[0].hp = 0;
        gBattleMons[1].hp = 0;
        gBattlerFaintMarks |= gBitTable[0];
        gBattlerFaintMarks |= gBitTable[1];
        gHitMarker |= HITMARKER_PLAYER_FAINTED;
        gBattleStruct->arenaLostPlayerMons |= gBitTable[gBattlerPartyIndexes[0]];
        gBattleStruct->arenaLostOpponentMons |= gBitTable[gBattlerPartyIndexes[1]];
        gDisableStructs[0].truantSwitchInHack = 1;
        gDisableStructs[1].truantSwitchInHack = 1;
        break;
    case VARIOUS_EMIT_YESNOBOX:
        BtlController_EmitYesNoBox(B_COMM_TO_CONTROLLER);
        MarkBattlerForControllerExec(gActiveBattler);
        break;
    case VARIOUS_DRAW_ARENA_REF_TEXT_BOX:
        DrawArenaRefereeTextBox();
        break;
    case VARIOUS_ERASE_ARENA_REF_TEXT_BOX:
        EraseArenaRefereeTextBox();
        break;
    case VARIOUS_ARENA_JUDGMENT_STRING:
        BattleStringExpandPlaceholdersToDisplayedString(gRefereeStringsTable[gBattlescriptCurrInstr[1]]);
        BattlePutTextOnWindow(gDisplayedStringBattle, ARENA_WIN_JUDGMENT_TEXT);
        break;
    case VARIOUS_ARENA_WAIT_STRING:
        if (IsTextPrinterActive(ARENA_WIN_JUDGMENT_TEXT))
            return;
        break;
    case VARIOUS_WAIT_CRY:
        if (!IsCryFinished())
            return;
        break;
    case VARIOUS_RETURN_OPPONENT_MON1:
        gActiveBattler = 1;
        if (gBattleMons[gActiveBattler].hp != 0)
        {
            BtlController_EmitReturnMonToBall(B_COMM_TO_CONTROLLER, FALSE);
            MarkBattlerForControllerExec(gActiveBattler);
        }
        break;
    case VARIOUS_RETURN_OPPONENT_MON2:
        if (gBattlersCount > 3)
        {
            gActiveBattler = 3;
            if (gBattleMons[gActiveBattler].hp != 0)
            {
                BtlController_EmitReturnMonToBall(B_COMM_TO_CONTROLLER, FALSE);
                MarkBattlerForControllerExec(gActiveBattler);
            }
        }
        break;
    case VARIOUS_VOLUME_DOWN:
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x55);
        break;
    case VARIOUS_VOLUME_UP:
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100);
        break;
    case VARIOUS_SET_ALREADY_STATUS_MOVE_ATTEMPT:
        gBattleStruct->alreadyStatusedMoveAttempt |= gBitTable[gActiveBattler];
        break;
    case VARIOUS_PALACE_TRY_ESCAPE_STATUS:
        if (BattlePalace_TryEscapeStatus(gActiveBattler))
            return;
        break;
    case VARIOUS_SET_TELEPORT_OUTCOME:
        if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
            gBattleOutcome = B_OUTCOME_PLAYER_TELEPORTED;
        else
            gBattleOutcome = B_OUTCOME_MON_TELEPORTED;
        break;
    case VARIOUS_PLAY_TRAINER_DEFEATED_MUSIC:
        BtlController_EmitPlayFanfareOrBGM(B_COMM_TO_CONTROLLER, gMpCoopBattle ? MP_Coop_VictorySong() : MP_RegionVictorySong(MUS_VICTORY_TRAINER), TRUE);
        MarkBattlerForControllerExec(gActiveBattler);
        break;
    case VARIOUS_MP_COOP_CAUGHT_ONE:
        // Moemon Co-op: the caught one's name for "Gotcha!", and with two wild
        // Pokemon, is the other one still out?
        PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, gBattlerTarget, gBattlerPartyIndexes[gBattlerTarget]);
        if (MP_Coop_OtherWildOut(gBattlerTarget))
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + 3);
        else
            gBattlescriptCurrInstr += 3 + sizeof(void *);   // the script pointer (ptrvalue)
        return;
    case VARIOUS_MP_COOP_REMOVE_CAUGHT:
    {
        // Moemon Co-op: the caught Pokemon (already gone into its ball) leaves the battle
        u16 zero = 0;
        gBattleMons[gBattlerTarget].hp = 0;
        SetMonData(&gEnemyParty[gBattlerPartyIndexes[gBattlerTarget]], MON_DATA_HP, &zero);
        gAbsentBattlerFlags |= gBitTable[gBattlerTarget];
        // Both screens: its health bar goes (2 = the co-op "caught" value); the battle's song went on under the
        // catch's jingle (src/mp/mp_catchjingle.c), never started again
        gActiveBattler = gBattlerTarget;
        BtlController_EmitSpriteInvisibility(B_COMM_TO_CONTROLLER, 2);
        MarkBattlerForControllerExec(gActiveBattler);
        break;
    }
    case VARIOUS_MP_COOP_USE_ITEM:
        MpCoopUseItem();
        return;
    case VARIOUS_MP_CATCH_EXP:
    {
        // Moemon Co-op: the caught Pokemon gives EXP like a faint (Moemon Kai, the user 2026-11-06: all of it, however
        // much HP it had left; before, the share of its HP knocked off, at least 10%)
        u32 maxHP = gBattleMons[gBattlerTarget].maxHP, hp = gBattleMons[gBattlerTarget].hp;
        sMpCatchExpPercent = 100;
        MPNet_Log("catch exp: hp %u/%u, %u%% of a faint", (unsigned)hp, (unsigned)maxHP, (unsigned)sMpCatchExpPercent);
        break;
    }
    case VARIOUS_MP_COOP_ITEM_STATUS:
        // The new status into both games' copy of that Moemon
        if (sMpItem.bench)
        {
            gActiveBattler = sMpItem.owner;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 1 << sMpItem.slot, 4, &sMpItem.status);
        }
        else
        {
            gActiveBattler = gBattlerTarget;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, 4, &gBattleMons[gBattlerTarget].status1);
        }
        MarkBattlerForControllerExec(gActiveBattler);
        break;
    }

    gBattlescriptCurrInstr += 3;
}

 // Protect and Endure
static void Cmd_setprotectlike(void)
{
    bool8 notLastTurn = TRUE;
    u16 lastMove = gLastResultingMoves[gBattlerAttacker];

    if (lastMove != MOVE_PROTECT && lastMove != MOVE_DETECT && lastMove != MOVE_ENDURE)
        gDisableStructs[gBattlerAttacker].protectUses = 0;

    if (gCurrentTurnActionNumber == (gBattlersCount - 1))
        notLastTurn = FALSE;

    if (sProtectSuccessRates[gDisableStructs[gBattlerAttacker].protectUses] >= Random() && notLastTurn)
    {
        if (gBattleMoves[gCurrentMove].effect == EFFECT_PROTECT)
        {
            gProtectStructs[gBattlerAttacker].protected = 1;
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_PROTECTED_ITSELF;
        }
        if (gBattleMoves[gCurrentMove].effect == EFFECT_ENDURE)
        {
            gProtectStructs[gBattlerAttacker].endured = 1;
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_BRACED_ITSELF;
        }
        gDisableStructs[gBattlerAttacker].protectUses++;
    }
    else
    {
        gDisableStructs[gBattlerAttacker].protectUses = 0;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_PROTECT_FAILED;
        gMoveResultFlags |= MOVE_RESULT_MISSED;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_tryexplosion(void)
{
    if (gBattleControllerExecFlags)
        return;

    // Explosion can only fail if any battler has Damp
    for (gBattlerTarget = 0; gBattlerTarget < gBattlersCount; gBattlerTarget++)
    {
        if (gBattleMons[gBattlerTarget].ability == ABILITY_DAMP)
            break;
    }

    if (gBattlerTarget == gBattlersCount)
    {
        // Success, no battlers with Damp. Drop user's HP bar to 0
        gActiveBattler = gBattlerAttacker;
        gBattleMoveDamage = gBattleMons[gActiveBattler].hp;
        BtlController_EmitHealthBarUpdate(B_COMM_TO_CONTROLLER, INSTANT_HP_BAR_DROP);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr++;

        // Find first target
        for (gBattlerTarget = 0; gBattlerTarget < gBattlersCount; gBattlerTarget++)
        {
            if (gBattlerTarget == gBattlerAttacker)
                continue;
            if (!(gAbsentBattlerFlags & gBitTable[gBattlerTarget]))
                break;
        }
    }
    else
    {
        // Failed, a battler has Damp
        gLastUsedAbility = ABILITY_DAMP;
        RecordAbilityBattle(gBattlerTarget, gBattleMons[gBattlerTarget].ability);
        gBattlescriptCurrInstr = BattleScript_DampStopsExplosion;
    }
}

static void Cmd_setatkhptozero(void)
{
    if (gBattleControllerExecFlags)
        return;

    gActiveBattler = gBattlerAttacker;
    gBattleMons[gActiveBattler].hp = 0;
    BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HP_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].hp), &gBattleMons[gActiveBattler].hp);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr++;
}

static void Cmd_jumpifnexttargetvalid(void)
{
    const u8 *jumpPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);

    if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
    {
        for (gBattlerTarget++; ; gBattlerTarget++)
        {
            if (gBattlerTarget == gBattlerAttacker)
                continue;
            if (!(gAbsentBattlerFlags & gBitTable[gBattlerTarget]))
                break;
        }

        if (gBattlerTarget >= gBattlersCount)
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        else
            gBattlescriptCurrInstr = jumpPtr;
    }
    else
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_tryhealhalfhealth(void)
{
    const u8 *failPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);

    if (gBattlescriptCurrInstr[DSIZE8BIT + DSIZEPTR] == BS_ATTACKER)
        gBattlerTarget = gBattlerAttacker;

    gBattleMoveDamage = gBattleMons[gBattlerTarget].maxHP / 2;
    if (gBattleMoveDamage == 0)
        gBattleMoveDamage = 1;
    gBattleMoveDamage *= -1;

    if (gBattleMons[gBattlerTarget].hp == gBattleMons[gBattlerTarget].maxHP)
        gBattlescriptCurrInstr = failPtr;
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZE8BIT;
}

static void Cmd_trymirrormove(void)
{
    s32 validMovesCount;
    s32 i;
    u16 move;
    u16 validMoves[MAX_BATTLERS_COUNT];

    for (i = 0; i < (MAX_BATTLERS_COUNT - 1); i++) // -1 to exclude the user
        validMoves[i] = MOVE_NONE;

    for (validMovesCount = 0, i = 0; i < gBattlersCount; i++)
    {
        if (i != gBattlerAttacker)
        {
            move = T1_READ_16(i * 2 + gBattlerAttacker * LAST_TAKEN_MOVE_FROM_STRIDE + gBattleStruct->lastTakenMoveFrom);

            if (move != MOVE_NONE && move != MOVE_UNAVAILABLE)
            {
                validMoves[validMovesCount] = move;
                validMovesCount++;
            }
        }
    }

    move = T1_READ_16(gBattleStruct->lastTakenMove + gBattlerAttacker * 2);

    if (move != MOVE_NONE && move != MOVE_UNAVAILABLE)
    {
        gHitMarker &= ~HITMARKER_ATTACKSTRING_PRINTED;
        gCurrentMove = move;
        gBattlerTarget = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
        gBattlescriptCurrInstr = gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect];
    }
    else if (validMovesCount != 0)
    {
        gHitMarker &= ~HITMARKER_ATTACKSTRING_PRINTED;
        i = Random() % validMovesCount;
        gCurrentMove = validMoves[i];
        gBattlerTarget = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
        gBattlescriptCurrInstr = gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect];
    }
    else // no valid moves found
    {
        gSpecialStatuses[gBattlerAttacker].ppNotAffectedByPressure = TRUE;
        gBattlescriptCurrInstr++;
    }
}

static void Cmd_setrain(void)
{
    if (gBattleWeather & B_WEATHER_RAIN)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_WEATHER_FAILED;
    }
    else
    {
        gBattleWeather = B_WEATHER_RAIN_TEMPORARY;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STARTED_RAIN;
        gWishFutureKnock.weatherDuration = MP_Gen4_WeatherTurns(gBattlerAttacker, HOLD_EFFECT_DAMP_ROCK);
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_setreflect(void)
{
    if (gSideStatuses[GET_BATTLER_SIDE(gBattlerAttacker)] & SIDE_STATUS_REFLECT)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SIDE_STATUS_FAILED;
    }
    else
    {
        gSideStatuses[GET_BATTLER_SIDE(gBattlerAttacker)] |= SIDE_STATUS_REFLECT;
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].reflectTimer = MP_Gen4_ScreenTurns(gBattlerAttacker);
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].reflectBattlerId = gBattlerAttacker;

        if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE && CountAliveMonsInBattle(BATTLE_ALIVE_ATK_SIDE) >= 2)   // (Moemon Co-op: >= for triples)
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_REFLECT_DOUBLE;
        else
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_REFLECT_SINGLE;
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_setseeded(void)
{
    if (gMoveResultFlags & MOVE_RESULT_NO_EFFECT || gStatuses3[gBattlerTarget] & STATUS3_LEECHSEED)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_LEECH_SEED_MISS;
    }
    else if (IS_BATTLER_OF_TYPE(gBattlerTarget, TYPE_GRASS))
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_LEECH_SEED_FAIL;
    }
    else
    {
        gStatuses3[gBattlerTarget] &= ~STATUS3_LEECHSEED_BATTLER;
        gStatuses3[gBattlerTarget] |= STATUS3_LEECHSEED_FROM(gBattlerAttacker);
        gStatuses3[gBattlerTarget] |= STATUS3_LEECHSEED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_LEECH_SEED_SET;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_manipulatedamage(void)
{
    switch (gBattlescriptCurrInstr[1])
    {
    case DMG_CHANGE_SIGN:
        gBattleMoveDamage *= -1;
        break;
    case DMG_RECOIL_FROM_MISS:
        gBattleMoveDamage /= 2;
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;
        if ((gBattleMons[gBattlerTarget].maxHP / 2) < gBattleMoveDamage)
            gBattleMoveDamage = gBattleMons[gBattlerTarget].maxHP / 2;
        break;
    case DMG_DOUBLED:
        gBattleMoveDamage *= 2;
        break;
    }

    gBattlescriptCurrInstr += 2;
}

static void Cmd_trysetrest(void)
{
    const u8 *failJump = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    gActiveBattler = gBattlerTarget = gBattlerAttacker;
    gBattleMoveDamage = gBattleMons[gBattlerTarget].maxHP * (-1);

    if (gBattleMons[gBattlerTarget].hp == gBattleMons[gBattlerTarget].maxHP)
    {
        gBattlescriptCurrInstr = failJump;
    }
    else
    {
        if (gBattleMons[gBattlerTarget].status1 & ((u8)(~STATUS1_SLEEP)))
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_REST_STATUSED;
        else
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_REST;

        gBattleMons[gBattlerTarget].status1 = STATUS1_SLEEP_TURN(3);
        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].status1), &gBattleMons[gActiveBattler].status1);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_jumpifnotfirstturn(void)
{
    const u8 *failJump = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);

    if (gDisableStructs[gBattlerAttacker].isFirstTurn)
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    else
        gBattlescriptCurrInstr = failJump;
}

static void Cmd_nop(void)
{
    gBattlescriptCurrInstr++;
}

bool8 UproarWakeUpCheck(u8 battler)
{
    s32 i;

    for (i = 0; i < gBattlersCount; i++)
    {
        if (!(gBattleMons[i].status2 & STATUS2_UPROAR) || gBattleMons[battler].ability == ABILITY_SOUNDPROOF)
            continue;

        gBattleScripting.battler = i;

        if (gBattlerTarget == 0xFF)
            gBattlerTarget = i;
        else if (gBattlerTarget == i)
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CANT_SLEEP_UPROAR;
        else
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_UPROAR_KEPT_AWAKE;

        break;
    }

    if (i == gBattlersCount)
        return FALSE;
    else
        return TRUE;
}

static void Cmd_jumpifcantmakeasleep(void)
{
    const u8 *jumpPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);

    if (UproarWakeUpCheck(gBattlerTarget))
    {
        gBattlescriptCurrInstr = jumpPtr;
    }
    else if (gBattleMons[gBattlerTarget].ability == ABILITY_INSOMNIA
            || gBattleMons[gBattlerTarget].ability == ABILITY_VITAL_SPIRIT)
    {
        gLastUsedAbility = gBattleMons[gBattlerTarget].ability;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STAYED_AWAKE_USING;
        gBattlescriptCurrInstr = jumpPtr;
        RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
    }
    else
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_stockpile(void)
{
    if (gDisableStructs[gBattlerAttacker].stockpileCounter == 3)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CANT_STOCKPILE;
    }
    else
    {
        gDisableStructs[gBattlerAttacker].stockpileCounter++;

        PREPARE_BYTE_NUMBER_BUFFER(gBattleTextBuff1, 1, gDisableStructs[gBattlerAttacker].stockpileCounter)

        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STOCKPILED;
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_stockpiletobasedamage(void)
{
    const u8 *jumpPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    if (gDisableStructs[gBattlerAttacker].stockpileCounter == 0)
    {
        gBattlescriptCurrInstr = jumpPtr;
    }
    else
    {
        if (gBattleCommunication[MISS_TYPE] != B_MSG_PROTECTED)
        {
            gBattleMoveDamage = CalculateBaseDamage(&gBattleMons[gBattlerAttacker], &gBattleMons[gBattlerTarget], gCurrentMove,
                                                    gSideStatuses[GET_BATTLER_SIDE(gBattlerTarget)], 0,
                                                    0, gBattlerAttacker, gBattlerTarget)
                                * gDisableStructs[gBattlerAttacker].stockpileCounter;
            gBattleScripting.animTurn = gDisableStructs[gBattlerAttacker].stockpileCounter;

            if (gProtectStructs[gBattlerAttacker].helpingHand)
                gBattleMoveDamage = gBattleMoveDamage * 15 / 10;
        }

        gDisableStructs[gBattlerAttacker].stockpileCounter = 0;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_stockpiletohpheal(void)
{
    const u8 *jumpPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);

    if (gDisableStructs[gBattlerAttacker].stockpileCounter == 0)
    {
        gBattlescriptCurrInstr = jumpPtr;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SWALLOW_FAILED;
    }
    else if (gBattleMons[gBattlerAttacker].maxHP == gBattleMons[gBattlerAttacker].hp)
    {
        gDisableStructs[gBattlerAttacker].stockpileCounter = 0;
        gBattlescriptCurrInstr = jumpPtr;
        gBattlerTarget = gBattlerAttacker;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SWALLOW_FULL_HP;
    }
    else
    {
        gBattleMoveDamage = gBattleMons[gBattlerAttacker].maxHP / (1 << (3 - gDisableStructs[gBattlerAttacker].stockpileCounter));

        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;
        gBattleMoveDamage *= -1;

        gBattleScripting.animTurn = gDisableStructs[gBattlerAttacker].stockpileCounter;
        gDisableStructs[gBattlerAttacker].stockpileCounter = 0;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        gBattlerTarget = gBattlerAttacker;
    }
}

static void Cmd_negativedamage(void)
{
    gBattleMoveDamage = -(gHpDealt / 2);
    if (MP_Gen4_HoldEffect(gBattlerAttacker) == HOLD_EFFECT_BIG_ROOT)   // Moemon Kai: BIG ROOT
        gBattleMoveDamage = gBattleMoveDamage * 13 / 10;
    if (gBattleMoveDamage == 0)
        gBattleMoveDamage = -1;

    gBattlescriptCurrInstr++;
}

#define STAT_CHANGE_WORKED      0
#define STAT_CHANGE_DIDNT_WORK  1

static u8 ChangeStatBuffs(s8 statValue, u8 statId, u8 flags, const u8 *BS_ptr)
{
    bool8 certain = FALSE;
    bool8 notProtectAffected = FALSE;
    u32 index;

    if (flags & MOVE_EFFECT_AFFECTS_USER)
        gActiveBattler = gBattlerAttacker;
    else
        gActiveBattler = gBattlerTarget;

    flags &= ~MOVE_EFFECT_AFFECTS_USER;

    if (flags & MOVE_EFFECT_CERTAIN)
        certain++;
    flags &= ~MOVE_EFFECT_CERTAIN;

    if (flags & STAT_CHANGE_NOT_PROTECT_AFFECTED)
        notProtectAffected++;
    flags &= ~STAT_CHANGE_NOT_PROTECT_AFFECTED;

    PREPARE_STAT_BUFFER(gBattleTextBuff1, statId)

    if (gBattleMons[gActiveBattler].ability == ABILITY_CONTRARY   // Moemon Kai: CONTRARY turns the change around,
     || (MP_Gen59_IntimidateRaises(gActiveBattler) && gLastUsedAbility == ABILITY_INTIMIDATE && statValue < 0))   // GUARD DOG INTIMIDATE
        statValue ^= STAT_BUFF_NEGATIVE;

    if (statValue <= -1) // Stat decrease.
    {
        if (gSideTimers[GET_BATTLER_SIDE(gActiveBattler)].mistTimer
            && !certain && gCurrentMove != MOVE_CURSE)
        {
            if (flags == STAT_CHANGE_ALLOW_PTR)
            {
                if (gSpecialStatuses[gActiveBattler].statLowered)
                {
                    gBattlescriptCurrInstr = BS_ptr;
                }
                else
                {
                    BattleScriptPush(BS_ptr);
                    gBattleScripting.battler = gActiveBattler;
                    gBattlescriptCurrInstr = BattleScript_MistProtected;
                    gSpecialStatuses[gActiveBattler].statLowered = 1;
                }
            }
            return STAT_CHANGE_DIDNT_WORK;
        }
        else if (gCurrentMove != MOVE_CURSE
                 && notProtectAffected != TRUE && JumpIfMoveAffectedByProtect(0))
        {
            gBattlescriptCurrInstr = BattleScript_ButItFailed;
            return STAT_CHANGE_DIDNT_WORK;
        }
        else if ((gBattleMons[gActiveBattler].ability == ABILITY_CLEAR_BODY
                  || gBattleMons[gActiveBattler].ability == ABILITY_WHITE_SMOKE
                  || gBattleMons[gActiveBattler].ability == ABILITY_FULL_METAL_BODY   // Moemon Kai: Gen 7
                  || MP_Gen59_FlowerVeil(gActiveBattler))                            // Moemon Kai: Gen 6
                 && !certain && gCurrentMove != MOVE_CURSE)
        {
            if (flags == STAT_CHANGE_ALLOW_PTR)
            {
                if (gSpecialStatuses[gActiveBattler].statLowered)
                {
                    gBattlescriptCurrInstr = BS_ptr;
                }
                else
                {
                    BattleScriptPush(BS_ptr);
                    gBattleScripting.battler = gActiveBattler;
                    gBattlescriptCurrInstr = BattleScript_AbilityNoStatLoss;
                    gLastUsedAbility = gBattleMons[gActiveBattler].ability;
                    RecordAbilityBattle(gActiveBattler, gLastUsedAbility);
                    gSpecialStatuses[gActiveBattler].statLowered = 1;
                }
            }
            return STAT_CHANGE_DIDNT_WORK;
        }
        else if (gBattleMons[gActiveBattler].ability == ABILITY_KEEN_EYE
                 && !certain && statId == STAT_ACC)
        {
            if (flags == STAT_CHANGE_ALLOW_PTR)
            {
                BattleScriptPush(BS_ptr);
                gBattleScripting.battler = gActiveBattler;
                gBattlescriptCurrInstr = BattleScript_AbilityNoSpecificStatLoss;
                gLastUsedAbility = gBattleMons[gActiveBattler].ability;
                RecordAbilityBattle(gActiveBattler, gLastUsedAbility);
            }
            return STAT_CHANGE_DIDNT_WORK;
        }
        else if (((gBattleMons[gActiveBattler].ability == ABILITY_HYPER_CUTTER && statId == STAT_ATK)
                  || (gBattleMons[gActiveBattler].ability == ABILITY_BIG_PECKS && statId == STAT_DEF))   // Moemon Kai: Gen 5
                 && !certain)
        {
            if (flags == STAT_CHANGE_ALLOW_PTR)
            {
                BattleScriptPush(BS_ptr);
                gBattleScripting.battler = gActiveBattler;
                gBattlescriptCurrInstr = BattleScript_AbilityNoSpecificStatLoss;
                gLastUsedAbility = gBattleMons[gActiveBattler].ability;
                RecordAbilityBattle(gActiveBattler, gLastUsedAbility);
            }
            return STAT_CHANGE_DIDNT_WORK;
        }
        else if (gBattleMons[gActiveBattler].ability == ABILITY_SHIELD_DUST && flags == 0)
        {
            return STAT_CHANGE_DIDNT_WORK;
        }
        else // try to decrease
        {
            statValue = -GET_STAT_BUFF_VALUE(statValue);
            if (gBattleMons[gActiveBattler].ability == ABILITY_SIMPLE)   // Moemon Kai: SIMPLE
                statValue *= 2;
            gBattleTextBuff2[0] = B_BUFF_PLACEHOLDER_BEGIN;
            index = 1;
            if (statValue <= -2)
            {
                gBattleTextBuff2[1] = B_BUFF_STRING;
                gBattleTextBuff2[2] = STRINGID_STATHARSHLY;
                gBattleTextBuff2[3] = STRINGID_STATHARSHLY >> 8;
                index = 4;
            }
            gBattleTextBuff2[index++] = B_BUFF_STRING;
            gBattleTextBuff2[index++] = STRINGID_STATFELL;
            gBattleTextBuff2[index++] = STRINGID_STATFELL >> 8;
            gBattleTextBuff2[index] = B_BUFF_EOS;

            if (gBattleMons[gActiveBattler].statStages[statId] == MIN_STAT_STAGE)
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STAT_WONT_DECREASE;
            else
                gBattleCommunication[MULTISTRING_CHOOSER] = (gBattlerTarget == gActiveBattler); // B_MSG_ATTACKER_STAT_FELL or B_MSG_DEFENDER_STAT_FELL
        }
    }
    else // stat increase
    {
        statValue = GET_STAT_BUFF_VALUE(statValue);
        if (gBattleMons[gActiveBattler].ability == ABILITY_SIMPLE)   // Moemon Kai: SIMPLE
            statValue *= 2;
        gBattleTextBuff2[0] = B_BUFF_PLACEHOLDER_BEGIN;
        index = 1;
        if (statValue >= 2)
        {
            gBattleTextBuff2[1] = B_BUFF_STRING;
            gBattleTextBuff2[2] = STRINGID_STATSHARPLY;
            gBattleTextBuff2[3] = STRINGID_STATSHARPLY >> 8;
            index = 4;
        }
        gBattleTextBuff2[index++] = B_BUFF_STRING;
        gBattleTextBuff2[index++] = STRINGID_STATROSE;
        gBattleTextBuff2[index++] = STRINGID_STATROSE >> 8;
        gBattleTextBuff2[index] = B_BUFF_EOS;

        if (gBattleMons[gActiveBattler].statStages[statId] == MAX_STAT_STAGE)
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STAT_WONT_INCREASE;
        else
            gBattleCommunication[MULTISTRING_CHOOSER] = (gBattlerTarget == gActiveBattler); // B_MSG_ATTACKER_STAT_ROSE or B_MSG_DEFENDER_STAT_ROSE
    }

    if (statValue < 0 && gBattleMons[gActiveBattler].statStages[statId] > MIN_STAT_STAGE)
        MP_Gen59_OnStatLowered(gActiveBattler);   // Moemon Kai: LASH OUT, DEFIANT, COMPETITIVE
    if (statValue > 0 && gBattleMons[gActiveBattler].statStages[statId] < MAX_STAT_STAGE)
        MP_Gen59_OnStatRaised(gActiveBattler, statId, statValue);   // Moemon Kai: OPPORTUNIST
    gBattleMons[gActiveBattler].statStages[statId] += statValue;
    if (gBattleMons[gActiveBattler].statStages[statId] < MIN_STAT_STAGE)
        gBattleMons[gActiveBattler].statStages[statId] = MIN_STAT_STAGE;
    if (gBattleMons[gActiveBattler].statStages[statId] > MAX_STAT_STAGE)
        gBattleMons[gActiveBattler].statStages[statId] = MAX_STAT_STAGE;

    if (gBattleCommunication[MULTISTRING_CHOOSER] == B_MSG_STAT_WONT_INCREASE && flags & STAT_CHANGE_ALLOW_PTR)
        gMoveResultFlags |= MOVE_RESULT_MISSED;

    if (gBattleCommunication[MULTISTRING_CHOOSER] == B_MSG_STAT_WONT_INCREASE && !(flags & STAT_CHANGE_ALLOW_PTR))
        return STAT_CHANGE_DIDNT_WORK;

    return STAT_CHANGE_WORKED;
}

static void Cmd_statbuffchange(void)
{
    const u8 *jumpPtr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    if (ChangeStatBuffs(gBattleScripting.statChanger & 0xF0, GET_STAT_BUFF_ID(gBattleScripting.statChanger), gBattlescriptCurrInstr[DSIZE8BIT], jumpPtr) == STAT_CHANGE_WORKED)
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

// Haze
static void Cmd_normalisebuffs(void)
{
    s32 i, j;

    for (i = 0; i < gBattlersCount; i++)
    {
        for (j = 0; j < NUM_BATTLE_STATS; j++)
            gBattleMons[i].statStages[j] = DEFAULT_STAT_STAGE;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_setbide(void)
{
    gBattleMons[gBattlerAttacker].status2 |= STATUS2_MULTIPLETURNS;
    gLockedMoves[gBattlerAttacker] = gCurrentMove;
    gBideDmg[gBattlerAttacker] = 0;
    gBattleMons[gBattlerAttacker].status2 |= STATUS2_BIDE_TURN(2);

    gBattlescriptCurrInstr++;
}

static void Cmd_confuseifrepeatingattackends(void)
{
    if (!(gBattleMons[gBattlerAttacker].status2 & STATUS2_LOCK_CONFUSE))
        gBattleCommunication[MOVE_EFFECT_BYTE] = (MOVE_EFFECT_THRASH | MOVE_EFFECT_AFFECTS_USER);

    gBattlescriptCurrInstr++;
}

static void Cmd_setmultihitcounter(void)
{
    if (gBattlescriptCurrInstr[1])
    {
        gMultiHitCounter = gBattlescriptCurrInstr[1];
    }
    else
    {
        gMultiHitCounter = Random() & 3;
        if (gMultiHitCounter > 1)
            gMultiHitCounter = (Random() & 3) + 2;
        else
            gMultiHitCounter += 2;
        if (gBattleMons[gBattlerAttacker].ability == ABILITY_SKILL_LINK)   // Moemon Kai: SKILL LINK
            gMultiHitCounter = 5;
    }

    gBattlescriptCurrInstr += 2;
}

static void Cmd_initmultihitstring(void)
{
    PREPARE_BYTE_NUMBER_BUFFER(gBattleScripting.multihitString, 1, 0)

    gBattlescriptCurrInstr++;
}

static bool8 TryDoForceSwitchOut(void)
{
    if (gBattleMons[gBattlerAttacker].level >= gBattleMons[gBattlerTarget].level)
    {
        *(gBattleStruct->battlerPartyIndexes + gBattlerTarget) = gBattlerPartyIndexes[gBattlerTarget];
    }
    else
    {
        u16 random = Random() & 0xFF;
        if ((u32)((random * (gBattleMons[gBattlerAttacker].level + gBattleMons[gBattlerTarget].level) >> 8) + 1) <= (gBattleMons[gBattlerTarget].level / 4))
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + 1);
            return FALSE;
        }
        *(gBattleStruct->battlerPartyIndexes + gBattlerTarget) = gBattlerPartyIndexes[gBattlerTarget];
    }

    gBattlescriptCurrInstr = BattleScript_SuccessForceOut;
    return TRUE;
}

static void Cmd_forcerandomswitch(void)
{
    s32 i;
    s32 battler1PartyId = 0;
    s32 battler2PartyId = 0;

    s32 firstMonId;
    s32 lastMonId = 0;
    s32 monsCount;
    struct Pokemon *party = NULL;
    s32 validMons = 0;
    s32 minNeeded;

    if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER))
    {
        if (GetBattlerSide(gBattlerTarget) == B_SIDE_PLAYER)
            party = gPlayerParty;
        else
            party = gEnemyParty;

        if (IS_TRIPLE_BATTLE())
        {
            // Moemon Co-op: a triple brings in one of the target's own (its player's two, or the trainer's pool)
            // that isn't out on its side; the halves of three below would take another player's Pokemon or one
            // that's already out
            s32 candidates[PARTY_SIZE], count = 0;
            MP_TripleSwitchRange(gBattlerTarget, &firstMonId, &lastMonId);
            for (i = firstMonId; i < lastMonId; i++)
            {
                if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE
                 && !GetMonData(&party[i], MON_DATA_IS_EGG) && !MP_SEALED(party, i)
                 && GetMonData(&party[i], MON_DATA_HP) != 0
                 && !MP_IsPartyIdOnSide(gBattlerTarget, i))
                    candidates[count++] = i;
            }
            if (count == 0)
                gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
            else if (TryDoForceSwitchOut())
                *(gBattleStruct->monToSwitchIntoId + gBattlerTarget) = candidates[Random() % count];
            return;
        }

        if ((gBattleTypeFlags & BATTLE_TYPE_BATTLE_TOWER && gBattleTypeFlags & BATTLE_TYPE_LINK)
            || (gBattleTypeFlags & BATTLE_TYPE_BATTLE_TOWER && gBattleTypeFlags & BATTLE_TYPE_RECORDED_LINK)
            || (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER))
        {
            if ((gBattlerTarget & BIT_FLANK) != B_FLANK_LEFT)
            {
                firstMonId = PARTY_SIZE / 2;
                #ifdef BUGFIX
                lastMonId = PARTY_SIZE - 1;
                #else
                lastMonId = PARTY_SIZE;
                #endif
            }
            else
            {
                firstMonId = 0;
                #ifdef BUGFIX
                lastMonId = PARTY_SIZE / 2 - 1;
                #else
                lastMonId = PARTY_SIZE / 2;
                #endif
            }
            monsCount = PARTY_SIZE / 2;
            minNeeded = 1;
            battler2PartyId = gBattlerPartyIndexes[gBattlerTarget];
            battler1PartyId = gBattlerPartyIndexes[BATTLE_PARTNER(gBattlerTarget)];
        }
        else if ((gBattleTypeFlags & BATTLE_TYPE_MULTI && gBattleTypeFlags & BATTLE_TYPE_LINK)
                 || (gBattleTypeFlags & BATTLE_TYPE_MULTI && gBattleTypeFlags & BATTLE_TYPE_RECORDED_LINK))
        {
            if (GetLinkTrainerFlankId(GetBattlerMultiplayerId(gBattlerTarget)) == B_FLANK_RIGHT)
            {
                firstMonId = PARTY_SIZE / 2;
                #ifdef BUGFIX
                lastMonId = PARTY_SIZE - 1;
                #else
                lastMonId = PARTY_SIZE;
                #endif
            }
            else
            {
                firstMonId = 0;
                #ifdef BUGFIX
                lastMonId = PARTY_SIZE / 2 - 1;
                #else
                lastMonId = PARTY_SIZE / 2;
                #endif
            }
            monsCount = PARTY_SIZE / 2;
            minNeeded = 1;
            battler2PartyId = gBattlerPartyIndexes[gBattlerTarget];
            battler1PartyId = gBattlerPartyIndexes[BATTLE_PARTNER(gBattlerTarget)];
        }
        else if (gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS)
        {
            if (GetBattlerSide(gBattlerTarget) == B_SIDE_PLAYER)
            {
                firstMonId = 0;
                #ifdef BUGFIX
                lastMonId = PARTY_SIZE - 1;
                #else
                lastMonId = PARTY_SIZE;
                #endif
                monsCount = PARTY_SIZE;
                minNeeded = 2; // since there are two opponents, it has to be a double battle
            }
            else
            {
                if ((gBattlerTarget & BIT_FLANK) != B_FLANK_LEFT)
                {
                    firstMonId = PARTY_SIZE / 2;
                    #ifdef BUGFIX
                    lastMonId = PARTY_SIZE - 1;
                    #else
                    lastMonId = PARTY_SIZE;
                    #endif
                }
                else
                {
                    firstMonId = 0;
                    #ifdef BUGFIX
                    lastMonId = PARTY_SIZE / 2 - 1;
                    #else
                    lastMonId = PARTY_SIZE / 2;
                    #endif
                }
                monsCount = PARTY_SIZE / 2;
                minNeeded = 1;
            }
            battler2PartyId = gBattlerPartyIndexes[gBattlerTarget];
            battler1PartyId = gBattlerPartyIndexes[BATTLE_PARTNER(gBattlerTarget)];
        }
        else if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
        {
            firstMonId = 0;
            #ifdef BUGFIX
            lastMonId = PARTY_SIZE - 1;
            #else
            lastMonId = PARTY_SIZE;
            #endif
            monsCount = PARTY_SIZE;
            minNeeded = 2;
            battler2PartyId = gBattlerPartyIndexes[gBattlerTarget];
            battler1PartyId = gBattlerPartyIndexes[BATTLE_PARTNER(gBattlerTarget)];
        }
        else
        {
            firstMonId = 0;
            #ifdef BUGFIX
            lastMonId = PARTY_SIZE - 1;
            #else
            lastMonId = PARTY_SIZE;
            #endif
            monsCount = PARTY_SIZE;
            minNeeded = 1;
            battler2PartyId = gBattlerPartyIndexes[gBattlerTarget]; // there is only one Pokémon out in single battles
            battler1PartyId = gBattlerPartyIndexes[gBattlerTarget];
        }

        for (i = firstMonId; i < lastMonId; i++)
        {
            if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE
             && !GetMonData(&party[i], MON_DATA_IS_EGG) && !MP_SEALED(party, i)
             && GetMonData(&party[i], MON_DATA_HP) != 0)
             {
                 validMons++;
             }
        }

        if (validMons <= minNeeded)
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
        else
        {
            if (TryDoForceSwitchOut())
            {
                do
                {
                    do
                    {
                        i = Random() % monsCount;
                        i += firstMonId;
                    }
                    while (i == battler2PartyId || i == battler1PartyId);
                } while (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE
                       || GetMonData(&party[i], MON_DATA_IS_EGG) == TRUE
                       || GetMonData(&party[i], MON_DATA_HP) == 0); //should be one while loop, but that doesn't match.
        // Bug: If the opponent uses forced switchout moves in a Multi Battle, the player side party
        //      might get the order messed up where the mons appear in the wrong slots of the party screen.
        //      This causes a hardlock when all mons on the player side are knocked out and the player
        //      can't select their mon that's on the partner side of the party screen.
        //      To fix this, the below code is moved inside the 'if (TryDoForceSwitchOut())' block by moving the brace further down.
        #ifndef BUGFIX
            }
        #endif
            *(gBattleStruct->monToSwitchIntoId + gBattlerTarget) = i;

            if (!IsMultiBattle())
                SwitchPartyOrder(gBattlerTarget);

            if ((gBattleTypeFlags & BATTLE_TYPE_LINK && gBattleTypeFlags & BATTLE_TYPE_BATTLE_TOWER)
                || (gBattleTypeFlags & BATTLE_TYPE_LINK && gBattleTypeFlags & BATTLE_TYPE_MULTI)
                || (gBattleTypeFlags & BATTLE_TYPE_RECORDED_LINK && gBattleTypeFlags & BATTLE_TYPE_BATTLE_TOWER)
                || (gBattleTypeFlags & BATTLE_TYPE_RECORDED_LINK && gBattleTypeFlags & BATTLE_TYPE_MULTI))
            {
                SwitchPartyOrderLinkMulti(gBattlerTarget, i, 0);
                SwitchPartyOrderLinkMulti(BATTLE_PARTNER(gBattlerTarget), i, 1);
            }

            if (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER)
                SwitchPartyOrderInGameMulti(gBattlerTarget, i);
        #ifdef BUGFIX
            }
        #endif
        }
    }
    else
    {
        TryDoForceSwitchOut();
    }
}

// Randomly changes user's type to one of its moves' type
static void Cmd_tryconversiontypechange(void)
{
    u8 validMoves = 0;
    u8 moveChecked;
    u8 moveType;

    while (validMoves < MAX_MON_MOVES)
    {
        if (gBattleMons[gBattlerAttacker].moves[validMoves] == MOVE_NONE)
            break;

        validMoves++;
    }

    for (moveChecked = 0; moveChecked < validMoves; moveChecked++)
    {
        moveType = gBattleMoves[gBattleMons[gBattlerAttacker].moves[moveChecked]].type;

        if (moveType == TYPE_MYSTERY)
        {
            if (IS_BATTLER_OF_TYPE(gBattlerAttacker, TYPE_GHOST))
                moveType = TYPE_GHOST;
            else
                moveType = TYPE_NORMAL;
        }
        if (moveType != gBattleMons[gBattlerAttacker].types[0]
            && moveType != gBattleMons[gBattlerAttacker].types[1])
        {
            break;
        }
    }

    if (moveChecked == validMoves)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        do
        {
            while ((moveChecked = MOD(Random(), MAX_MON_MOVES)) >= validMoves);

            moveType = gBattleMoves[gBattleMons[gBattlerAttacker].moves[moveChecked]].type;

            if (moveType == TYPE_MYSTERY)
            {
                if (IS_BATTLER_OF_TYPE(gBattlerAttacker, TYPE_GHOST))
                    moveType = TYPE_GHOST;
                else
                    moveType = TYPE_NORMAL;
            }
        }
        while (moveType == gBattleMons[gBattlerAttacker].types[0] || moveType == gBattleMons[gBattlerAttacker].types[1]);

        SET_BATTLER_TYPE(gBattlerAttacker, moveType);
        PREPARE_TYPE_BUFFER(gBattleTextBuff1, moveType);

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_givepaydaymoney(void)
{
    if (!(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK)) && gPaydayMoney != 0)
    {
        u32 bonusMoney = gPaydayMoney * gBattleStruct->moneyMultiplier;
        AddMoney(&gSaveBlock1Ptr->money, bonusMoney);

        PREPARE_HWORD_NUMBER_BUFFER(gBattleTextBuff1, 5, bonusMoney)

        BattleScriptPush(gBattlescriptCurrInstr + 1);
        gBattlescriptCurrInstr = BattleScript_PrintPayDayMoneyString;
    }
    else
    {
        gBattlescriptCurrInstr++;
    }
}

static void Cmd_setlightscreen(void)
{
    if (gSideStatuses[GET_BATTLER_SIDE(gBattlerAttacker)] & SIDE_STATUS_LIGHTSCREEN)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SIDE_STATUS_FAILED;
    }
    else
    {
        gSideStatuses[GET_BATTLER_SIDE(gBattlerAttacker)] |= SIDE_STATUS_LIGHTSCREEN;
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].lightscreenTimer = MP_Gen4_ScreenTurns(gBattlerAttacker);
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].lightscreenBattlerId = gBattlerAttacker;

        if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE && CountAliveMonsInBattle(BATTLE_ALIVE_ATK_SIDE) >= 2)   // (Moemon Co-op: >= for triples)
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_LIGHTSCREEN_DOUBLE;
        else
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_LIGHTSCREEN_SINGLE;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_tryKO(void)
{
    u8 holdEffect, param;

    if (gBattleMons[gBattlerTarget].item == ITEM_ENIGMA_BERRY)
    {
       holdEffect = gEnigmaBerries[gBattlerTarget].holdEffect;
       param = gEnigmaBerries[gBattlerTarget].holdEffectParam;
    }
    else
    {
        holdEffect = GetItemHoldEffect(gBattleMons[gBattlerTarget].item);
        param = GetItemHoldEffectParam(gBattleMons[gBattlerTarget].item);
    }

    gPotentialItemEffectBattler = gBattlerTarget;

    if (MP_Gen4_FocusSash(gBattlerTarget))   // Moemon Kai: FOCUS SASH
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    if (holdEffect == HOLD_EFFECT_FOCUS_BAND && (Random() % 100) < param)
    {
        RecordItemEffectBattle(gBattlerTarget, HOLD_EFFECT_FOCUS_BAND);
        gSpecialStatuses[gBattlerTarget].focusBanded = 1;
    }

    if (gBattleMons[gBattlerTarget].ability == ABILITY_STURDY)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gLastUsedAbility = ABILITY_STURDY;
        gBattlescriptCurrInstr = BattleScript_SturdyPreventsOHKO;
        RecordAbilityBattle(gBattlerTarget, ABILITY_STURDY);
    }
    else
    {
        u16 chance;
        if (!(gStatuses3[gBattlerTarget] & STATUS3_ALWAYS_HITS))
        {
            chance = gBattleMoves[gCurrentMove].accuracy + (gBattleMons[gBattlerAttacker].level - gBattleMons[gBattlerTarget].level);
            if (Random() % 100 + 1 < chance && gBattleMons[gBattlerAttacker].level >= gBattleMons[gBattlerTarget].level)
                chance = TRUE;
            else
                chance = FALSE;
        }
        else if (gDisableStructs[gBattlerTarget].battlerWithSureHit == gBattlerAttacker
                 && gBattleMons[gBattlerAttacker].level >= gBattleMons[gBattlerTarget].level)
        {
            chance = TRUE;
        }
        else
        {
            chance = gBattleMoves[gCurrentMove].accuracy + (gBattleMons[gBattlerAttacker].level - gBattleMons[gBattlerTarget].level);
            if (Random() % 100 + 1 < chance && gBattleMons[gBattlerAttacker].level >= gBattleMons[gBattlerTarget].level)
                chance = TRUE;
            else
                chance = FALSE;
        }
        if (chance)
        {
            if (gProtectStructs[gBattlerTarget].endured)
            {
                gBattleMoveDamage = gBattleMons[gBattlerTarget].hp - 1;
                gMoveResultFlags |= MOVE_RESULT_FOE_ENDURED;
            }
            else if (gSpecialStatuses[gBattlerTarget].focusBanded)
            {
                gBattleMoveDamage = gBattleMons[gBattlerTarget].hp - 1;
                gMoveResultFlags |= MOVE_RESULT_FOE_HUNG_ON;
                gLastUsedItem = gBattleMons[gBattlerTarget].item;
            }
            else
            {
                gBattleMoveDamage = gBattleMons[gBattlerTarget].hp;
                gMoveResultFlags |= MOVE_RESULT_ONE_HIT_KO;
            }
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        }
        else
        {
            gMoveResultFlags |= MOVE_RESULT_MISSED;
            if (gBattleMons[gBattlerAttacker].level >= gBattleMons[gBattlerTarget].level)
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_KO_MISS;
            else
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_KO_UNAFFECTED;
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
    }
}

// Super Fang
static void Cmd_damagetohalftargethp(void)
{
    gBattleMoveDamage = gBattleMons[gBattlerTarget].hp / 2;
    if (gBattleMoveDamage == 0)
        gBattleMoveDamage = 1;

    gBattlescriptCurrInstr++;
}

static void Cmd_setsandstorm(void)
{
    if (gBattleWeather & B_WEATHER_SANDSTORM)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_WEATHER_FAILED;
    }
    else
    {
        gBattleWeather = B_WEATHER_SANDSTORM_TEMPORARY;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STARTED_SANDSTORM;
        gWishFutureKnock.weatherDuration = MP_Gen4_WeatherTurns(gBattlerAttacker, HOLD_EFFECT_SMOOTH_ROCK);
    }
    gBattlescriptCurrInstr++;
}

// Sandstorm / hail damage for one battler this turn (0: not hit)
static s32 MpWeatherDamageFor(u8 battler)
{
    s32 damage = 0;
    if (WEATHER_HAS_EFFECT)
    {
        if (gBattleWeather & B_WEATHER_SANDSTORM)
        {
            if (gBattleMons[battler].types[0] != TYPE_ROCK
                && gBattleMons[battler].types[0] != TYPE_STEEL
                && gBattleMons[battler].types[0] != TYPE_GROUND
                && gBattleMons[battler].types[1] != TYPE_ROCK
                && gBattleMons[battler].types[1] != TYPE_STEEL
                && gBattleMons[battler].types[1] != TYPE_GROUND
                && gBattleMons[battler].ability != ABILITY_SAND_VEIL
                && !(gStatuses3[battler] & STATUS3_UNDERGROUND)
                && !(gStatuses3[battler] & STATUS3_UNDERWATER))
            {
                damage = gBattleMons[battler].maxHP / 16;
                if (damage == 0)
                    damage = 1;
            }
            else
            {
                damage = 0;
            }
        }
        if (gBattleWeather & B_WEATHER_HAIL)
        {
            if (!IS_BATTLER_OF_TYPE(battler, TYPE_ICE)
                && !(gStatuses3[battler] & STATUS3_UNDERGROUND)
                && !(gStatuses3[battler] & STATUS3_UNDERWATER))
            {
                damage = gBattleMons[battler].maxHP / 16;
                if (damage == 0)
                    damage = 1;
            }
            else
            {
                damage = 0;
            }
        }
    }
    else
    {
        damage = 0;
    }

    if (gAbsentBattlerFlags & gBitTable[battler])
        damage = 0;

    return damage;
}

static void Cmd_weatherdamage(void)
{
    gBattleMoveDamage = MpWeatherDamageFor(gBattlerAttacker);
    gBattlescriptCurrInstr++;
}

static void Cmd_tryinfatuating(void)
{
    struct Pokemon *monAttacker, *monTarget;
    u16 speciesAttacker, speciesTarget;
    u32 personalityAttacker, personalityTarget;

    if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
        monAttacker = &gPlayerParty[gBattlerPartyIndexes[gBattlerAttacker]];
    else
        monAttacker = &gEnemyParty[gBattlerPartyIndexes[gBattlerAttacker]];

    if (GetBattlerSide(gBattlerTarget) == B_SIDE_PLAYER)
        monTarget = &gPlayerParty[gBattlerPartyIndexes[gBattlerTarget]];
    else
        monTarget = &gEnemyParty[gBattlerPartyIndexes[gBattlerTarget]];

    speciesAttacker = GetMonData(monAttacker, MON_DATA_SPECIES);
    personalityAttacker = GetMonData(monAttacker, MON_DATA_PERSONALITY);

    speciesTarget = GetMonData(monTarget, MON_DATA_SPECIES);
    personalityTarget = GetMonData(monTarget, MON_DATA_PERSONALITY);

    if (gBattleMons[gBattlerTarget].ability == ABILITY_OBLIVIOUS)
    {
        gBattlescriptCurrInstr = BattleScript_ObliviousPreventsAttraction;
        gLastUsedAbility = ABILITY_OBLIVIOUS;
        RecordAbilityBattle(gBattlerTarget, ABILITY_OBLIVIOUS);
    }
    else
    {
        if (GetGenderFromSpeciesAndPersonality(speciesAttacker, personalityAttacker) == GetGenderFromSpeciesAndPersonality(speciesTarget, personalityTarget)
            || gBattleMons[gBattlerTarget].status2 & STATUS2_INFATUATION
            || GetGenderFromSpeciesAndPersonality(speciesAttacker, personalityAttacker) == MON_GENDERLESS
            || GetGenderFromSpeciesAndPersonality(speciesTarget, personalityTarget) == MON_GENDERLESS)
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
        else
        {
            gBattleMons[gBattlerTarget].status2 |= STATUS2_INFATUATION;
            gBattlerInfatuatedWith[gBattlerTarget] = gBitTable[gBattlerAttacker];
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        }
    }
}

// Moemon Co-op: in a Triple Battle, the ally that is neither battler nor its
// BATTLE_PARTNER (battler 0 <-> 2 leaves 4, 4 <-> 0 leaves 2...)
static u8 MpThirdAlly(u8 battler)
{
    u8 b, partner = GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(battler)));
    for (b = 0; b < gBattlersCount; b++)
        if (b != battler && b != partner && GetBattlerSide(b) == GetBattlerSide(battler))
            return b;
    return MAX_BATTLERS_COUNT;
}

static void Cmd_updatestatusicon(void)
{
    if (gBattleControllerExecFlags)
        return;

    if (gBattlescriptCurrInstr[1] != BS_ATTACKER_WITH_PARTNER)
    {
        gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
        BtlController_EmitStatusIconUpdate(B_COMM_TO_CONTROLLER, gBattleMons[gActiveBattler].status1, gBattleMons[gActiveBattler].status2);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += 2;
    }
    else
    {
        gActiveBattler = gBattlerAttacker;
        if (!(gAbsentBattlerFlags & gBitTable[gActiveBattler]))
        {
            BtlController_EmitStatusIconUpdate(B_COMM_TO_CONTROLLER, gBattleMons[gActiveBattler].status1, gBattleMons[gActiveBattler].status2);
            MarkBattlerForControllerExec(gActiveBattler);
        }
        if ((gBattleTypeFlags & BATTLE_TYPE_DOUBLE))
        {
            gActiveBattler = GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(gBattlerAttacker)));
            if (!(gAbsentBattlerFlags & gBitTable[gActiveBattler]))
            {
                BtlController_EmitStatusIconUpdate(B_COMM_TO_CONTROLLER, gBattleMons[gActiveBattler].status1, gBattleMons[gActiveBattler].status2);
                MarkBattlerForControllerExec(gActiveBattler);
            }
        }
        // Moemon Co-op: a triple's third ally
        if (IS_TRIPLE_BATTLE())
        {
            gActiveBattler = MpThirdAlly(gBattlerAttacker);
            if (gActiveBattler < gBattlersCount && !(gAbsentBattlerFlags & gBitTable[gActiveBattler]))
            {
                BtlController_EmitStatusIconUpdate(B_COMM_TO_CONTROLLER, gBattleMons[gActiveBattler].status1, gBattleMons[gActiveBattler].status2);
                MarkBattlerForControllerExec(gActiveBattler);
            }
        }
        gBattlescriptCurrInstr += 2;
    }
}

static void Cmd_setmist(void)
{
    if (gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].mistTimer)
    {
        gMoveResultFlags |= MOVE_RESULT_FAILED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_MIST_FAILED;
    }
    else
    {
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].mistTimer = 5;
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].mistBattlerId = gBattlerAttacker;
        gSideStatuses[GET_BATTLER_SIDE(gBattlerAttacker)] |= SIDE_STATUS_MIST;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_MIST;
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_setfocusenergy(void)
{
    if (gBattleMons[gBattlerAttacker].status2 & STATUS2_FOCUS_ENERGY)
    {
        gMoveResultFlags |= MOVE_RESULT_FAILED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_FOCUS_ENERGY_FAILED;
    }
    else
    {
        gBattleMons[gBattlerAttacker].status2 |= STATUS2_FOCUS_ENERGY;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_GETTING_PUMPED;
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_transformdataexecution(void)
{
    gChosenMove = MOVE_UNAVAILABLE;
    gBattlescriptCurrInstr++;
    if (gBattleMons[gBattlerTarget].status2 & STATUS2_TRANSFORMED
        || gStatuses3[gBattlerTarget] & STATUS3_SEMI_INVULNERABLE)
    {
        gMoveResultFlags |= MOVE_RESULT_FAILED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_TRANSFORM_FAILED;
    }
    else
    {
        s32 i;
        u8 *battleMonAttacker, *battleMonTarget;

        gBattleMons[gBattlerAttacker].status2 |= STATUS2_TRANSFORMED;
        gDisableStructs[gBattlerAttacker].disabledMove = MOVE_NONE;
        gDisableStructs[gBattlerAttacker].disableTimer = 0;
        gDisableStructs[gBattlerAttacker].transformedMonPersonality = gBattleMons[gBattlerTarget].personality;
        gDisableStructs[gBattlerAttacker].mimickedMoves = 0;

        PREPARE_SPECIES_BUFFER(gBattleTextBuff1, gBattleMons[gBattlerTarget].species)

        battleMonAttacker = (u8 *)(&gBattleMons[gBattlerAttacker]);
        battleMonTarget = (u8 *)(&gBattleMons[gBattlerTarget]);

        for (i = 0; i < offsetof(struct BattlePokemon, pp); i++)
            battleMonAttacker[i] = battleMonTarget[i];

        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if (gBattleMoves[gBattleMons[gBattlerAttacker].moves[i]].pp < 5)
                gBattleMons[gBattlerAttacker].pp[i] = gBattleMoves[gBattleMons[gBattlerAttacker].moves[i]].pp;
            else
                gBattleMons[gBattlerAttacker].pp[i] = 5;
        }

        gActiveBattler = gBattlerAttacker;
        BtlController_EmitResetActionMoveSelection(B_COMM_TO_CONTROLLER, RESET_MOVE_SELECTION);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_TRANSFORMED;
    }
}

static void Cmd_setsubstitute(void)
{
    u32 hp = gBattleMons[gBattlerAttacker].maxHP / 4;
    if (gBattleMons[gBattlerAttacker].maxHP / 4 == 0)
        hp = 1;

    if (gBattleMons[gBattlerAttacker].hp <= hp)
    {
        gBattleMoveDamage = 0;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SUBSTITUTE_FAILED;
    }
    else
    {
        gBattleMoveDamage = gBattleMons[gBattlerAttacker].maxHP / 4; // one bit value will only work for Pokémon which max hp can go to 1020(which is more than possible in games)
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;

        gBattleMons[gBattlerAttacker].status2 |= STATUS2_SUBSTITUTE;
        gBattleMons[gBattlerAttacker].status2 &= ~STATUS2_WRAPPED;
        gDisableStructs[gBattlerAttacker].substituteHP = gBattleMoveDamage;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_SUBSTITUTE;
        gHitMarker |= HITMARKER_IGNORE_SUBSTITUTE;
    }

    gBattlescriptCurrInstr++;
}

static bool8 IsMoveUncopyableByMimic(u16 move)
{
    s32 i;
    for (i = 0; sMovesForbiddenToCopy[i] != MIMIC_FORBIDDEN_END
                && sMovesForbiddenToCopy[i] != move; i++);

    return (sMovesForbiddenToCopy[i] != MIMIC_FORBIDDEN_END);
}

static void Cmd_mimicattackcopy(void)
{
    gChosenMove = MOVE_UNAVAILABLE;

    if (IsMoveUncopyableByMimic(gLastMoves[gBattlerTarget])
        || gBattleMons[gBattlerAttacker].status2 & STATUS2_TRANSFORMED
        || gLastMoves[gBattlerTarget] == MOVE_NONE
        || gLastMoves[gBattlerTarget] == MOVE_UNAVAILABLE)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        int i;

        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if (gBattleMons[gBattlerAttacker].moves[i] == gLastMoves[gBattlerTarget])
                break;
        }

        if (i == MAX_MON_MOVES)
        {
            gBattleMons[gBattlerAttacker].moves[gCurrMovePos] = gLastMoves[gBattlerTarget];
            if (gBattleMoves[gLastMoves[gBattlerTarget]].pp < 5)
                gBattleMons[gBattlerAttacker].pp[gCurrMovePos] = gBattleMoves[gLastMoves[gBattlerTarget]].pp;
            else
                gBattleMons[gBattlerAttacker].pp[gCurrMovePos] = 5;

            PREPARE_MOVE_BUFFER(gBattleTextBuff1, gLastMoves[gBattlerTarget])

            gDisableStructs[gBattlerAttacker].mimickedMoves |= gBitTable[gCurrMovePos];
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        }
        else
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
    }
}

static void Cmd_metronome(void)
{
    while (TRUE)
    {
        s32 i;

    #if MOVES_COUNT < 512
        // Original GF method of move selection is to pick a random
        // number between 1-511. 355-511 are not valid moves, so if it
        // picks in this range it retries. If MOVES_COUNT exceeds 511 we
        // instead use a simpler solution.
        gCurrentMove = (Random() & 0x1FF) + 1;
        if (gCurrentMove >= MOVES_COUNT)
            continue;
    #else
        // Just pick a valid move value (between 1 and MOVES_COUNT-1)
        gCurrentMove = (Random() % (MOVES_COUNT - 1)) + 1;
    #endif
        if (IS_MAKER_MOVE(gCurrentMove))
            continue;   // (Moemon Maker M3b: METRONOME stays with the game's own moves)

        for (i = 0; i < MAX_MON_MOVES; i++); // ?

        i = -1;
        while (TRUE)
        {
            i++;
            if (sMovesForbiddenToCopy[i] == gCurrentMove)
                break;
            if (sMovesForbiddenToCopy[i] == METRONOME_FORBIDDEN_END)
                break;
        }

        if (sMovesForbiddenToCopy[i] == METRONOME_FORBIDDEN_END)
        {
            gHitMarker &= ~HITMARKER_ATTACKSTRING_PRINTED;
            gBattlescriptCurrInstr = gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect];
            gBattlerTarget = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
            return;
        }
    }
}

static void Cmd_dmgtolevel(void)
{
    gBattleMoveDamage = gBattleMons[gBattlerAttacker].level;
    gBattlescriptCurrInstr++;
}

static void Cmd_psywavedamageeffect(void)
{
    s32 randDamage;

    while ((randDamage = Random() % 16) > 10);

    randDamage *= 10;
    gBattleMoveDamage = gBattleMons[gBattlerAttacker].level * (randDamage + 50) / 100;
    gBattlescriptCurrInstr++;
}

static void Cmd_counterdamagecalculator(void)
{
    u8 sideAttacker = GetBattlerSide(gBattlerAttacker);
    u8 sideTarget = GetBattlerSide(gProtectStructs[gBattlerAttacker].physicalBattlerId);

    if (gProtectStructs[gBattlerAttacker].physicalDmg
        && sideAttacker != sideTarget
        && gBattleMons[gProtectStructs[gBattlerAttacker].physicalBattlerId].hp)
    {
        gBattleMoveDamage = gProtectStructs[gBattlerAttacker].physicalDmg * 2;

        if (gSideTimers[sideTarget].followmeTimer && gBattleMons[gSideTimers[sideTarget].followmeTarget].hp)
            gBattlerTarget = gSideTimers[sideTarget].followmeTarget;
        else
            gBattlerTarget = gProtectStructs[gBattlerAttacker].physicalBattlerId;

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gSpecialStatuses[gBattlerAttacker].ppNotAffectedByPressure = 1;
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

// A copy of Cmd with the physical -> special field changes
static void Cmd_mirrorcoatdamagecalculator(void)
{
    u8 sideAttacker = GetBattlerSide(gBattlerAttacker);
    u8 sideTarget = GetBattlerSide(gProtectStructs[gBattlerAttacker].specialBattlerId);

    if (gProtectStructs[gBattlerAttacker].specialDmg && sideAttacker != sideTarget && gBattleMons[gProtectStructs[gBattlerAttacker].specialBattlerId].hp)
    {
        gBattleMoveDamage = gProtectStructs[gBattlerAttacker].specialDmg * 2;

        if (gSideTimers[sideTarget].followmeTimer && gBattleMons[gSideTimers[sideTarget].followmeTarget].hp)
            gBattlerTarget = gSideTimers[sideTarget].followmeTarget;
        else
            gBattlerTarget = gProtectStructs[gBattlerAttacker].specialBattlerId;

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gSpecialStatuses[gBattlerAttacker].ppNotAffectedByPressure = 1;
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_disablelastusedattack(void)
{
    s32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (gBattleMons[gBattlerTarget].moves[i] == gLastMoves[gBattlerTarget])
            break;
    }
    if (gDisableStructs[gBattlerTarget].disabledMove == MOVE_NONE
        && i != MAX_MON_MOVES && gBattleMons[gBattlerTarget].pp[i] != 0)
    {
        PREPARE_MOVE_BUFFER(gBattleTextBuff1, gBattleMons[gBattlerTarget].moves[i])

        gDisableStructs[gBattlerTarget].disabledMove = gBattleMons[gBattlerTarget].moves[i];
        gDisableStructs[gBattlerTarget].disableTimer = (Random() & 3) + 2;
        gDisableStructs[gBattlerTarget].disableTimerStartValue = gDisableStructs[gBattlerTarget].disableTimer; // used to save the random amount of turns?
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_trysetencore(void)
{
    s32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (gBattleMons[gBattlerTarget].moves[i] == gLastMoves[gBattlerTarget])
            break;
    }

    if (gLastMoves[gBattlerTarget] == MOVE_STRUGGLE
        || gLastMoves[gBattlerTarget] == MOVE_ENCORE
        || gLastMoves[gBattlerTarget] == MOVE_MIRROR_MOVE)
    {
        i = MAX_MON_MOVES;
    }

    if (gDisableStructs[gBattlerTarget].encoredMove == MOVE_NONE
        && i != MAX_MON_MOVES && gBattleMons[gBattlerTarget].pp[i] != 0)
    {
        gDisableStructs[gBattlerTarget].encoredMove = gBattleMons[gBattlerTarget].moves[i];
        gDisableStructs[gBattlerTarget].encoredMovePos = i;
        gDisableStructs[gBattlerTarget].encoreTimer = (Random() & 3) + 3;
        gDisableStructs[gBattlerTarget].encoreTimerStartValue = gDisableStructs[gBattlerTarget].encoreTimer;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_painsplitdmgcalc(void)
{
    if (!(gBattleMons[gBattlerTarget].status2 & STATUS2_SUBSTITUTE))
    {
        s32 hpDiff = (gBattleMons[gBattlerAttacker].hp + gBattleMons[gBattlerTarget].hp) / 2;
        s32 painSplitHp = gBattleMoveDamage = gBattleMons[gBattlerTarget].hp - hpDiff;
        u8 *storeLoc = (void *)(&gBattleScripting.painSplitHp);

        storeLoc[0] = (painSplitHp);
        storeLoc[1] = (painSplitHp & 0x0000FF00) >> 8;
        storeLoc[2] = (painSplitHp & 0x00FF0000) >> 16;
        storeLoc[3] = (painSplitHp & 0xFF000000) >> 24;

        gBattleMoveDamage = gBattleMons[gBattlerAttacker].hp - hpDiff;
        gSpecialStatuses[gBattlerTarget].shellBellDmg = IGNORE_SHELL_BELL;

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

// Conversion 2
static void Cmd_settypetorandomresistance(void)
{
    if (gLastLandedMoves[gBattlerAttacker] == MOVE_NONE
     || gLastLandedMoves[gBattlerAttacker] == MOVE_UNAVAILABLE)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else if (IsTwoTurnsMove(gLastLandedMoves[gBattlerAttacker])
            && gBattleMons[gLastHitBy[gBattlerAttacker]].status2 & STATUS2_MULTIPLETURNS)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        s32 i, j, rands;

        for (rands = 0; rands < 1000; rands++)
        {
            while (((i = Random() % 128) > sizeof(gTypeEffectiveness) / 3));

            i *= 3;

            if (TYPE_EFFECT_ATK_TYPE(i) == gLastHitByType[gBattlerAttacker]
                && TYPE_EFFECT_MULTIPLIER(i) <= TYPE_MUL_NOT_EFFECTIVE
                && !IS_BATTLER_OF_TYPE(gBattlerAttacker, TYPE_EFFECT_DEF_TYPE(i)))
            {
                SET_BATTLER_TYPE(gBattlerAttacker, TYPE_EFFECT_DEF_TYPE(i));
                PREPARE_TYPE_BUFFER(gBattleTextBuff1, TYPE_EFFECT_DEF_TYPE(i));

                gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
                return;
            }
        }

        for (j = 0, rands = 0; rands < sizeof(gTypeEffectiveness); j += 3, rands += 3)
        {
            switch (TYPE_EFFECT_ATK_TYPE(j))
            {
            case TYPE_ENDTABLE:
            case TYPE_FORESIGHT:
                break;
            default:
                if (TYPE_EFFECT_ATK_TYPE(j) == gLastHitByType[gBattlerAttacker]
                 && TYPE_EFFECT_MULTIPLIER(j) <= 5
                 && !IS_BATTLER_OF_TYPE(gBattlerAttacker, TYPE_EFFECT_DEF_TYPE(i)))
                {
                    SET_BATTLER_TYPE(gBattlerAttacker, TYPE_EFFECT_DEF_TYPE(rands));
                    PREPARE_TYPE_BUFFER(gBattleTextBuff1, TYPE_EFFECT_DEF_TYPE(rands))

                    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
                    return;
                }
                break;
            }
        }

        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_setalwayshitflag(void)
{
    gStatuses3[gBattlerTarget] &= ~STATUS3_ALWAYS_HITS;
    gStatuses3[gBattlerTarget] |= STATUS3_ALWAYS_HITS_TURN(2);
    gDisableStructs[gBattlerTarget].battlerWithSureHit = gBattlerAttacker;
    gBattlescriptCurrInstr++;
}

// Sketch
static void Cmd_copymovepermanently(void)
{
    gChosenMove = MOVE_UNAVAILABLE;

    if (!(gBattleMons[gBattlerAttacker].status2 & STATUS2_TRANSFORMED)
        && gLastPrintedMoves[gBattlerTarget] != MOVE_STRUGGLE
        && gLastPrintedMoves[gBattlerTarget] != MOVE_NONE
        && gLastPrintedMoves[gBattlerTarget] != MOVE_UNAVAILABLE
        && gLastPrintedMoves[gBattlerTarget] != MOVE_SKETCH)
    {
        s32 i;

        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if (gBattleMons[gBattlerAttacker].moves[i] == MOVE_SKETCH)
                continue;
            if (gBattleMons[gBattlerAttacker].moves[i] == gLastPrintedMoves[gBattlerTarget])
                break;
        }

        if (i != MAX_MON_MOVES)
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
        else // sketch worked
        {
            struct MovePPInfo movePPData;

            gBattleMons[gBattlerAttacker].moves[gCurrMovePos] = gLastPrintedMoves[gBattlerTarget];
            gBattleMons[gBattlerAttacker].pp[gCurrMovePos] = gBattleMoves[gLastPrintedMoves[gBattlerTarget]].pp;
            gActiveBattler = gBattlerAttacker;

            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                movePPData.moves[i] = gBattleMons[gBattlerAttacker].moves[i];
                movePPData.pp[i] = gBattleMons[gBattlerAttacker].pp[i];
            }
            movePPData.ppBonuses = gBattleMons[gBattlerAttacker].ppBonuses;

            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_MOVES_PP_BATTLE, 0, sizeof(movePPData), &movePPData);
            MarkBattlerForControllerExec(gActiveBattler);

            PREPARE_MOVE_BUFFER(gBattleTextBuff1, gLastPrintedMoves[gBattlerTarget])

            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        }
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static bool8 IsTwoTurnsMove(u16 move)
{
    if (gBattleMoves[move].effect == EFFECT_SKULL_BASH
     || gBattleMoves[move].effect == EFFECT_RAZOR_WIND
     || gBattleMoves[move].effect == EFFECT_SKY_ATTACK
     || gBattleMoves[move].effect == EFFECT_SOLAR_BEAM
     || gBattleMoves[move].effect == EFFECT_SEMI_INVULNERABLE
     || gBattleMoves[move].effect == EFFECT_BIDE)
        return TRUE;
    else
        return FALSE;
}

static bool8 IsInvalidForSleepTalkOrAssist(u16 move)
{
    if (move == MOVE_NONE
     || move == MOVE_SLEEP_TALK
     || move == MOVE_ASSIST
     || move == MOVE_MIRROR_MOVE
     || move == MOVE_METRONOME)
        return TRUE;
    else
        return FALSE;
}

static u8 AttacksThisTurn(u8 battler, u16 move) // Note: returns 1 if it's a charging turn, otherwise 2
{
    // first argument is unused
    if (gBattleMoves[move].effect == EFFECT_SOLAR_BEAM
        && (gBattleWeather & B_WEATHER_SUN))
        return 2;

    if (gBattleMoves[move].effect == EFFECT_SKULL_BASH
     || gBattleMoves[move].effect == EFFECT_RAZOR_WIND
     || gBattleMoves[move].effect == EFFECT_SKY_ATTACK
     || gBattleMoves[move].effect == EFFECT_SOLAR_BEAM
     || gBattleMoves[move].effect == EFFECT_SEMI_INVULNERABLE
     || gBattleMoves[move].effect == EFFECT_BIDE)
    {
        if ((gHitMarker & HITMARKER_CHARGING))
            return 1;
    }
    return 2;
}

static void Cmd_trychoosesleeptalkmove(void)
{
    s32 i;
    u8 unusableMovesBits = 0;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (IsInvalidForSleepTalkOrAssist(gBattleMons[gBattlerAttacker].moves[i])
            || gBattleMons[gBattlerAttacker].moves[i] == MOVE_FOCUS_PUNCH
            || gBattleMons[gBattlerAttacker].moves[i] == MOVE_UPROAR
            || IsTwoTurnsMove(gBattleMons[gBattlerAttacker].moves[i]))
        {
            unusableMovesBits |= gBitTable[i];
        }
    }

    unusableMovesBits = CheckMoveLimitations(gBattlerAttacker, unusableMovesBits, ~MOVE_LIMITATION_PP);
    if (unusableMovesBits == ALL_MOVES_MASK) // all 4 moves cannot be chosen
    {
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else // at least one move can be chosen
    {
        u32 movePosition;

        do
        {
            movePosition = MOD(Random(), MAX_MON_MOVES);
        } while ((gBitTable[movePosition] & unusableMovesBits));

        gCalledMove = gBattleMons[gBattlerAttacker].moves[movePosition];
        gCurrMovePos = movePosition;
        gHitMarker &= ~HITMARKER_ATTACKSTRING_PRINTED;
        gBattlerTarget = GetMoveTarget(gCalledMove, NO_TARGET_OVERRIDE);
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_setdestinybond(void)
{
    gBattleMons[gBattlerAttacker].status2 |= STATUS2_DESTINY_BOND;
    gBattlescriptCurrInstr++;
}

static void TrySetDestinyBondToHappen(void)
{
    u8 sideAttacker = GetBattlerSide(gBattlerAttacker);
    u8 sideTarget = GetBattlerSide(gBattlerTarget);
    if (gBattleMons[gBattlerTarget].status2 & STATUS2_DESTINY_BOND
        && sideAttacker != sideTarget
        && !(gHitMarker & HITMARKER_GRUDGE))
    {
        gHitMarker |= HITMARKER_DESTINYBOND;
    }
}

static void Cmd_trysetdestinybondtohappen(void)
{
    TrySetDestinyBondToHappen();
    gBattlescriptCurrInstr++;
}

static void Cmd_remaininghptopower(void)
{
    s32 i;
    s32 hpFraction = GetScaledHPFraction(gBattleMons[gBattlerAttacker].hp, gBattleMons[gBattlerAttacker].maxHP, 48);

    for (i = 0; i < (s32) sizeof(sFlailHpScaleToPowerTable); i += 2)
    {
        if (hpFraction <= sFlailHpScaleToPowerTable[i])
            break;
    }

    gDynamicBasePower = sFlailHpScaleToPowerTable[i + 1];
    gBattlescriptCurrInstr++;
}

static void Cmd_tryspiteppreduce(void)
{
    if (gLastMoves[gBattlerTarget] != MOVE_NONE
     && gLastMoves[gBattlerTarget] != MOVE_UNAVAILABLE)
    {
        s32 i;

        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if (gLastMoves[gBattlerTarget] == gBattleMons[gBattlerTarget].moves[i])
                break;
        }

        if (i != MAX_MON_MOVES && gBattleMons[gBattlerTarget].pp[i] > 1)
        {
            s32 ppToDeduct = (Random() & 3) + 2;
            if (gBattleMons[gBattlerTarget].pp[i] < ppToDeduct)
                ppToDeduct = gBattleMons[gBattlerTarget].pp[i];

            PREPARE_MOVE_BUFFER(gBattleTextBuff1, gLastMoves[gBattlerTarget])

            ConvertIntToDecimalStringN(gBattleTextBuff2, ppToDeduct, STR_CONV_MODE_LEFT_ALIGN, 1);

            PREPARE_BYTE_NUMBER_BUFFER(gBattleTextBuff2, 1, ppToDeduct)

            gBattleMons[gBattlerTarget].pp[i] -= ppToDeduct;
            gActiveBattler = gBattlerTarget;

            // if (MOVE_IS_PERMANENT(gActiveBattler, i)), but backwards
            if (!(gDisableStructs[gActiveBattler].mimickedMoves & gBitTable[i])
                && !(gBattleMons[gActiveBattler].status2 & STATUS2_TRANSFORMED))
            {
                BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_PPMOVE1_BATTLE + i, 0, sizeof(gBattleMons[gActiveBattler].pp[i]), &gBattleMons[gActiveBattler].pp[i]);
                MarkBattlerForControllerExec(gActiveBattler);
            }

            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;

            if (gBattleMons[gBattlerTarget].pp[i] == 0)
                CancelMultiTurnMoves(gBattlerTarget);
        }
        else
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_healpartystatus(void)
{
    u32 zero = 0;
    u8 toHeal = 0;

    if (gCurrentMove == MOVE_HEAL_BELL)
    {
        struct Pokemon *party;
        s32 i;

        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_BELL;

        if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
            party = gPlayerParty;
        else
            party = gEnemyParty;

        if (gBattleMons[gBattlerAttacker].ability != ABILITY_SOUNDPROOF)
        {
            gBattleMons[gBattlerAttacker].status1 = 0;
            gBattleMons[gBattlerAttacker].status2 &= ~STATUS2_NIGHTMARE;
        }
        else
        {
            RecordAbilityBattle(gBattlerAttacker, gBattleMons[gBattlerAttacker].ability);
            gBattleCommunication[MULTISTRING_CHOOSER] |= B_MSG_BELL_SOUNDPROOF_ATTACKER;
        }

        gActiveBattler = gBattleScripting.battler = GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(gBattlerAttacker)));

        if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
            && !(gAbsentBattlerFlags & gBitTable[gActiveBattler]))
        {
            if (gBattleMons[gActiveBattler].ability != ABILITY_SOUNDPROOF)
            {
                gBattleMons[gActiveBattler].status1 = 0;
                gBattleMons[gActiveBattler].status2 &= ~STATUS2_NIGHTMARE;
            }
            else
            {
                RecordAbilityBattle(gActiveBattler, gBattleMons[gActiveBattler].ability);
                gBattleCommunication[MULTISTRING_CHOOSER] |= B_MSG_BELL_SOUNDPROOF_PARTNER;
            }
        }

        // Because the above MULTISTRING_CHOOSER are ORd, if both are set then it will be B_MSG_BELL_BOTH_SOUNDPROOF

        // Moemon Co-op: a triple's third ally (its message is the partner's)
        if (IS_TRIPLE_BATTLE())
        {
            u8 third = MpThirdAlly(gBattlerAttacker);
            if (third < gBattlersCount && !(gAbsentBattlerFlags & gBitTable[third]))
            {
                if (gBattleMons[third].ability != ABILITY_SOUNDPROOF)
                {
                    gBattleMons[third].status1 = 0;
                    gBattleMons[third].status2 &= ~STATUS2_NIGHTMARE;
                }
                else
                {
                    RecordAbilityBattle(third, gBattleMons[third].ability);
                }
            }
        }

        for (i = 0; i < PARTY_SIZE; i++)
        {
            u16 species = GetMonData(&party[i], MON_DATA_SPECIES_OR_EGG);
            u8 abilityNum = GetMonData(&party[i], MON_DATA_ABILITY_NUM);

            if (species != SPECIES_NONE && species != SPECIES_EGG)
            {
                u16 ability;

                if (gBattlerPartyIndexes[gBattlerAttacker] == i)
                    ability = gBattleMons[gBattlerAttacker].ability;
                else if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
                         && gBattlerPartyIndexes[gActiveBattler] == i
                         && !(gAbsentBattlerFlags & gBitTable[gActiveBattler]))
                    ability = gBattleMons[gActiveBattler].ability;
                else
                    ability = GetAbilityBySpecies(species, abilityNum);

                if (ability != ABILITY_SOUNDPROOF)
                    toHeal |= (1 << i);
            }
        }
    }
    else // Aromatherapy
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SOOTHING_AROMA;
        toHeal = (1 << PARTY_SIZE) - 1;

        gBattleMons[gBattlerAttacker].status1 = 0;
        gBattleMons[gBattlerAttacker].status2 &= ~STATUS2_NIGHTMARE;

        gActiveBattler = GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(gBattlerAttacker)));
        if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
            && !(gAbsentBattlerFlags & gBitTable[gActiveBattler]))
        {
            gBattleMons[gActiveBattler].status1 = 0;
            gBattleMons[gActiveBattler].status2 &= ~STATUS2_NIGHTMARE;
        }
        if (IS_TRIPLE_BATTLE())   // Moemon Co-op: the third ally
        {
            u8 third = MpThirdAlly(gBattlerAttacker);
            if (third < gBattlersCount && !(gAbsentBattlerFlags & gBitTable[third]))
            {
                gBattleMons[third].status1 = 0;
                gBattleMons[third].status2 &= ~STATUS2_NIGHTMARE;
            }
        }

    }

    if (toHeal)
    {
        gActiveBattler = gBattlerAttacker;
        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, toHeal, sizeof(zero), &zero);
        MarkBattlerForControllerExec(gActiveBattler);
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_cursetarget(void)
{
    if (gBattleMons[gBattlerTarget].status2 & STATUS2_CURSED)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gBattleMons[gBattlerTarget].status2 |= STATUS2_CURSED;
        gBattleMoveDamage = gBattleMons[gBattlerAttacker].maxHP / 2;
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_trysetspikes(void)
{
    u8 targetSide = BATTLE_OPPOSITE(GetBattlerSide(gBattlerAttacker));

    if (gSideTimers[targetSide].spikesAmount == 3)
    {
        gSpecialStatuses[gBattlerAttacker].ppNotAffectedByPressure = 1;
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gSideStatuses[targetSide] |= SIDE_STATUS_SPIKES;
        gSideTimers[targetSide].spikesAmount++;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_setforesight(void)
{
    gBattleMons[gBattlerTarget].status2 |= STATUS2_FORESIGHT;
    gBattlescriptCurrInstr++;
}

static void Cmd_trysetperishsong(void)
{
    s32 i;
    s32 notAffectedCount = 0;

    for (i = 0; i < gBattlersCount; i++)
    {
        if (gStatuses3[i] & STATUS3_PERISH_SONG
            || gBattleMons[i].ability == ABILITY_SOUNDPROOF)
        {
            notAffectedCount++;
        }
        else
        {
            gStatuses3[i] |= STATUS3_PERISH_SONG;
            gDisableStructs[i].perishSongTimer = 3;
            gDisableStructs[i].perishSongTimerStartValue = 3;
        }
    }

    PressurePPLoseOnUsingPerishSong(gBattlerAttacker);

    if (notAffectedCount == gBattlersCount)
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
}

static void Cmd_rolloutdamagecalculation(void)
{
    if (gMoveResultFlags & MOVE_RESULT_NO_EFFECT)
    {
        CancelMultiTurnMoves(gBattlerAttacker);
        gBattlescriptCurrInstr = BattleScript_MoveMissedPause;
    }
    else
    {
        s32 i;

        if (!(gBattleMons[gBattlerAttacker].status2 & STATUS2_MULTIPLETURNS)) // first hit
        {
            gDisableStructs[gBattlerAttacker].rolloutTimer = 5;
            gDisableStructs[gBattlerAttacker].rolloutTimerStartValue = 5;
            gBattleMons[gBattlerAttacker].status2 |= STATUS2_MULTIPLETURNS;
            gLockedMoves[gBattlerAttacker] = gCurrentMove;
        }
        if (--gDisableStructs[gBattlerAttacker].rolloutTimer == 0) // last hit
        {
            gBattleMons[gBattlerAttacker].status2 &= ~STATUS2_MULTIPLETURNS;
        }

        gDynamicBasePower = gBattleMoves[gCurrentMove].power;

        for (i = 1; i < (5 - gDisableStructs[gBattlerAttacker].rolloutTimer); i++)
            gDynamicBasePower *= 2;

        if (gBattleMons[gBattlerAttacker].status2 & STATUS2_DEFENSE_CURL)
            gDynamicBasePower *= 2;

        gBattlescriptCurrInstr++;
    }
}

static void Cmd_jumpifconfusedandstatmaxed(void)
{
    if (gBattleMons[gBattlerTarget].status2 & STATUS2_CONFUSION
        && gBattleMons[gBattlerTarget].statStages[gBattlescriptCurrInstr[DSIZE8BIT]] == MAX_STAT_STAGE)
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

static void Cmd_furycuttercalc(void)
{
    if (gMoveResultFlags & MOVE_RESULT_NO_EFFECT)
    {
        gDisableStructs[gBattlerAttacker].furyCutterCounter = 0;
        gBattlescriptCurrInstr = BattleScript_MoveMissedPause;
    }
    else
    {
        s32 i;

        if (gDisableStructs[gBattlerAttacker].furyCutterCounter != 5)
            gDisableStructs[gBattlerAttacker].furyCutterCounter++;

        gDynamicBasePower = gBattleMoves[gCurrentMove].power;

        for (i = 1; i < gDisableStructs[gBattlerAttacker].furyCutterCounter; i++)
            gDynamicBasePower *= 2;

        gBattlescriptCurrInstr++;
    }
}

static void Cmd_friendshiptodamagecalculation(void)
{
    if (gBattleMoves[gCurrentMove].effect == EFFECT_RETURN)
        gDynamicBasePower = 10 * (gBattleMons[gBattlerAttacker].friendship) / 25;
    else // EFFECT_FRUSTRATION
        gDynamicBasePower = 10 * (MAX_FRIENDSHIP - gBattleMons[gBattlerAttacker].friendship) / 25;

    gBattlescriptCurrInstr++;
}

static void Cmd_presentdamagecalculation(void)
{
    s32 rand = Random() & 0xFF;

    if (rand < 102)
    {
        gDynamicBasePower = 40;
    }
    else if (rand < 178)
    {
        gDynamicBasePower = 80;
    }
    else if (rand < 204)
    {
        gDynamicBasePower = 120;
    }
    else
    {
        gBattleMoveDamage = gBattleMons[gBattlerTarget].maxHP / 4;
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;
        gBattleMoveDamage *= -1;
    }

    if (rand < 204)
    {
        gBattlescriptCurrInstr = BattleScript_HitFromCritCalc;
    }
    else if (gBattleMons[gBattlerTarget].maxHP == gBattleMons[gBattlerTarget].hp)
    {
        gBattlescriptCurrInstr = BattleScript_AlreadyAtFullHp;
    }
    else
    {
        gMoveResultFlags &= ~MOVE_RESULT_DOESNT_AFFECT_FOE;
        gBattlescriptCurrInstr = BattleScript_PresentHealTarget;
    }
}

static void Cmd_setsafeguard(void)
{
    if (gSideStatuses[GET_BATTLER_SIDE(gBattlerAttacker)] & SIDE_STATUS_SAFEGUARD)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SIDE_STATUS_FAILED;
    }
    else
    {
        gSideStatuses[GET_BATTLER_SIDE(gBattlerAttacker)] |= SIDE_STATUS_SAFEGUARD;
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].safeguardTimer = 5;
        gSideTimers[GET_BATTLER_SIDE(gBattlerAttacker)].safeguardBattlerId = gBattlerAttacker;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_SAFEGUARD;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_magnitudedamagecalculation(void)
{
    s32 magnitude = Random() % 100;

    if (magnitude < 5)
    {
        gDynamicBasePower = 10;
        magnitude = 4;
    }
    else if (magnitude < 15)
    {
        gDynamicBasePower = 30;
        magnitude = 5;
    }
    else if (magnitude < 35)
    {
        gDynamicBasePower = 50;
        magnitude = 6;
    }
    else if (magnitude < 65)
    {
        gDynamicBasePower = 70;
        magnitude = 7;
    }
    else if (magnitude < 85)
    {
        gDynamicBasePower = 90;
        magnitude = 8;
    }
    else if (magnitude < 95)
    {
        gDynamicBasePower = 110;
        magnitude = 9;
    }
    else
    {
        gDynamicBasePower = 150;
        magnitude = 10;
    }

    PREPARE_BYTE_NUMBER_BUFFER(gBattleTextBuff1, 2, magnitude)

    for (gBattlerTarget = 0; gBattlerTarget < gBattlersCount; gBattlerTarget++)
    {
        if (gBattlerTarget == gBattlerAttacker)
            continue;
        if (!(gAbsentBattlerFlags & gBitTable[gBattlerTarget])) // a valid target was found
            break;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_jumpifnopursuitswitchdmg(void)
{
    if (gMultiHitCounter == 1)
    {
        if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
            gBattlerTarget = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        else
            gBattlerTarget = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    }
    else
    {
        if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
            gBattlerTarget = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
        else
            gBattlerTarget = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
    }

    if (gChosenActionByBattler[gBattlerTarget] == B_ACTION_USE_MOVE
        && gBattlerAttacker == *(gBattleStruct->moveTarget + gBattlerTarget)
        && !(gBattleMons[gBattlerTarget].status1 & (STATUS1_SLEEP | STATUS1_FREEZE))
        && gBattleMons[gBattlerAttacker].hp
        && !gDisableStructs[gBattlerTarget].truantCounter
        && gChosenMoveByBattler[gBattlerTarget] == MOVE_PURSUIT)
    {
        s32 i;

        for (i = 0; i < gBattlersCount; i++)
        {
            if (gBattlerByTurnOrder[i] == gBattlerTarget)
                gActionsByTurnOrder[i] = B_ACTION_TRY_FINISH;
        }

        gCurrentMove = MOVE_PURSUIT;
        gCurrMovePos = gChosenMovePos = *(gBattleStruct->chosenMovePositions + gBattlerTarget);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        gBattleScripting.animTurn = 1;
        gHitMarker &= ~HITMARKER_ATTACKSTRING_PRINTED;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_setsunny(void)
{
    if (gBattleWeather & B_WEATHER_SUN)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_WEATHER_FAILED;
    }
    else
    {
        gBattleWeather = B_WEATHER_SUN_TEMPORARY;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STARTED_SUNLIGHT;
        gWishFutureKnock.weatherDuration = MP_Gen4_WeatherTurns(gBattlerAttacker, HOLD_EFFECT_HEAT_ROCK);
    }

    gBattlescriptCurrInstr++;
}

// Belly Drum
static void Cmd_maxattackhalvehp(void)
{
    u32 halfHp = gBattleMons[gBattlerAttacker].maxHP / 2;

    if (!(gBattleMons[gBattlerAttacker].maxHP / 2))
        halfHp = 1;

    if (gBattleMons[gBattlerAttacker].statStages[STAT_ATK] < MAX_STAT_STAGE
        && gBattleMons[gBattlerAttacker].hp > halfHp)
    {
        gBattleMons[gBattlerAttacker].statStages[STAT_ATK] = MAX_STAT_STAGE;
        gBattleMoveDamage = gBattleMons[gBattlerAttacker].maxHP / 2;
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

// Psych Up
static void Cmd_copyfoestats(void)
{
    s32 i;

    for (i = 0; i < NUM_BATTLE_STATS; i++)
    {
        gBattleMons[gBattlerAttacker].statStages[i] = gBattleMons[gBattlerTarget].statStages[i];
    }

    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR; // Has an unused jump ptr(possibly for a failed attempt) parameter.
}

static void Cmd_rapidspinfree(void)
{
    if (gBattleMons[gBattlerAttacker].status2 & STATUS2_WRAPPED)
    {
        gBattleScripting.battler = gBattlerTarget;
        gBattleMons[gBattlerAttacker].status2 &= ~STATUS2_WRAPPED;
        gBattlerTarget = *(gBattleStruct->wrappedBy + gBattlerAttacker);

        gBattleTextBuff1[0] = B_BUFF_PLACEHOLDER_BEGIN;
        gBattleTextBuff1[1] = B_BUFF_MOVE;
        gBattleTextBuff1[2] = *(gBattleStruct->wrappedMove + gBattlerAttacker * 2 + 0);
        gBattleTextBuff1[3] = *(gBattleStruct->wrappedMove + gBattlerAttacker * 2 + 1);
        gBattleTextBuff1[4] = B_BUFF_EOS;

        BattleScriptPushCursor();
        gBattlescriptCurrInstr = BattleScript_WrapFree;
    }
    else if (gStatuses3[gBattlerAttacker] & STATUS3_LEECHSEED)
    {
        gStatuses3[gBattlerAttacker] &= ~STATUS3_LEECHSEED;
        gStatuses3[gBattlerAttacker] &= ~STATUS3_LEECHSEED_BATTLER;
        BattleScriptPushCursor();
        gBattlescriptCurrInstr = BattleScript_LeechSeedFree;
    }
    else if (gSideStatuses[GetBattlerSide(gBattlerAttacker)] & SIDE_STATUS_SPIKES)
    {
        gSideStatuses[GetBattlerSide(gBattlerAttacker)] &= ~SIDE_STATUS_SPIKES;
        gSideTimers[GetBattlerSide(gBattlerAttacker)].spikesAmount = 0;
        BattleScriptPushCursor();
        gBattlescriptCurrInstr = BattleScript_SpikesFree;
    }
    else
    {
        gBattlescriptCurrInstr++;
    }
}

static void Cmd_setdefensecurlbit(void)
{
    gBattleMons[gBattlerAttacker].status2 |= STATUS2_DEFENSE_CURL;
    gBattlescriptCurrInstr++;
}

static void Cmd_recoverbasedonsunlight(void)
{
    gBattlerTarget = gBattlerAttacker;

    if (gBattleMons[gBattlerAttacker].hp != gBattleMons[gBattlerAttacker].maxHP)
    {
        if (gBattleWeather == 0 || !WEATHER_HAS_EFFECT)
            gBattleMoveDamage = gBattleMons[gBattlerAttacker].maxHP / 2;
        else if (gBattleWeather & B_WEATHER_SUN)
            gBattleMoveDamage = 20 * gBattleMons[gBattlerAttacker].maxHP / 30;
        else // not sunny weather
            gBattleMoveDamage = gBattleMons[gBattlerAttacker].maxHP / 4;

        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;
        gBattleMoveDamage *= -1;

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_hiddenpowercalc(void)
{
    u8 powerBits = ((gBattleMons[gBattlerAttacker].hpIV & 2) >> 1)
                 | ((gBattleMons[gBattlerAttacker].attackIV & 2) << 0)
                 | ((gBattleMons[gBattlerAttacker].defenseIV & 2) << 1)
                 | ((gBattleMons[gBattlerAttacker].speedIV & 2) << 2)
                 | ((gBattleMons[gBattlerAttacker].spAttackIV & 2) << 3)
                 | ((gBattleMons[gBattlerAttacker].spDefenseIV & 2) << 4);

    u8 typeBits  = ((gBattleMons[gBattlerAttacker].hpIV & 1) << 0)
                 | ((gBattleMons[gBattlerAttacker].attackIV & 1) << 1)
                 | ((gBattleMons[gBattlerAttacker].defenseIV & 1) << 2)
                 | ((gBattleMons[gBattlerAttacker].speedIV & 1) << 3)
                 | ((gBattleMons[gBattlerAttacker].spAttackIV & 1) << 4)
                 | ((gBattleMons[gBattlerAttacker].spDefenseIV & 1) << 5);

    gDynamicBasePower = (40 * powerBits) / 63 + 30;

    // Subtract 3 instead of 1 below because 2 types are excluded (TYPE_NORMAL and TYPE_MYSTERY)
    // The final + 1 skips past Normal, and the following conditional skips TYPE_MYSTERY
    gBattleStruct->dynamicMoveType = ((NUMBER_OF_MON_TYPES - 3) * typeBits) / 63 + 1;
    if (gBattleStruct->dynamicMoveType >= TYPE_MYSTERY)
        gBattleStruct->dynamicMoveType++;
    gBattleStruct->dynamicMoveType |= F_DYNAMIC_TYPE_IGNORE_PHYSICALITY | F_DYNAMIC_TYPE_SET;

    gBattlescriptCurrInstr++;
}

static void Cmd_selectfirstvalidtarget(void)
{
    for (gBattlerTarget = 0; gBattlerTarget < gBattlersCount; gBattlerTarget++)
    {
        if (gBattlerTarget == gBattlerAttacker)
            continue;
        if (!(gAbsentBattlerFlags & gBitTable[gBattlerTarget]))
            break;
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_trysetfutureattack(void)
{
    if (gWishFutureKnock.futureSightCounter[gBattlerTarget] != 0)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gSideStatuses[GET_BATTLER_SIDE(gBattlerTarget)] |= SIDE_STATUS_FUTUREATTACK;
        gWishFutureKnock.futureSightMove[gBattlerTarget] = gCurrentMove;
        gWishFutureKnock.futureSightAttacker[gBattlerTarget] = gBattlerAttacker;
        gWishFutureKnock.futureSightCounter[gBattlerTarget] = 3;
        gWishFutureKnock.futureSightDmg[gBattlerTarget] = CalculateBaseDamage(&gBattleMons[gBattlerAttacker], &gBattleMons[gBattlerTarget], gCurrentMove,
                                                    gSideStatuses[GET_BATTLER_SIDE(gBattlerTarget)], 0,
                                                    0, gBattlerAttacker, gBattlerTarget);

        if (gProtectStructs[gBattlerAttacker].helpingHand)
            gWishFutureKnock.futureSightDmg[gBattlerTarget] = gWishFutureKnock.futureSightDmg[gBattlerTarget] * 15 / 10;

        if (gCurrentMove == MOVE_DOOM_DESIRE)
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_DOOM_DESIRE;
        else
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_FUTURE_SIGHT;

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_trydobeatup(void)
{
    struct Pokemon *party;

    if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
        party = gPlayerParty;
    else
        party = gEnemyParty;

    if (gBattleMons[gBattlerTarget].hp == 0)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        u8 beforeLoop = gBattleCommunication[0];
        for (;gBattleCommunication[0] < PARTY_SIZE; gBattleCommunication[0]++)
        {
            if (GetMonData(&party[gBattleCommunication[0]], MON_DATA_HP)
                && GetMonData(&party[gBattleCommunication[0]], MON_DATA_SPECIES_OR_EGG) != SPECIES_NONE
                && GetMonData(&party[gBattleCommunication[0]], MON_DATA_SPECIES_OR_EGG) != SPECIES_EGG
                && !GetMonData(&party[gBattleCommunication[0]], MON_DATA_STATUS))
                break;
        }

        if (gBattleCommunication[0] < PARTY_SIZE)
        {
            PREPARE_MON_NICK_WITH_PREFIX_BUFFER(gBattleTextBuff1, gBattlerAttacker, gBattleCommunication[0])

            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR + DSIZEPTR;

            gBattleMoveDamage = gSpeciesInfo[GetMonData(&party[gBattleCommunication[0]], MON_DATA_SPECIES)].baseAttack;
            gBattleMoveDamage *= gBattleMoves[gCurrentMove].power;
            gBattleMoveDamage *= (GetMonData(&party[gBattleCommunication[0]], MON_DATA_LEVEL) * 2 / 5 + 2);
            gBattleMoveDamage /= gSpeciesInfo[gBattleMons[gBattlerTarget].species].baseDefense;
            gBattleMoveDamage = (gBattleMoveDamage / 50) + 2;
            if (gProtectStructs[gBattlerAttacker].helpingHand)
                gBattleMoveDamage = gBattleMoveDamage * 15 / 10;

            gBattleCommunication[0]++;
        }
        else if (beforeLoop != 0)
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
        else
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZEPTR);
        }
    }
}

static void Cmd_setsemiinvulnerablebit(void)
{
    switch (gCurrentMove)
    {
    case MOVE_FLY:
    case MOVE_BOUNCE:
        gStatuses3[gBattlerAttacker] |= STATUS3_ON_AIR;
        break;
    case MOVE_DIG:
        gStatuses3[gBattlerAttacker] |= STATUS3_UNDERGROUND;
        break;
    case MOVE_DIVE:
        gStatuses3[gBattlerAttacker] |= STATUS3_UNDERWATER;
        break;
    case MOVE_SHADOW_FORCE: // Moemon Kai
        gStatuses3[gBattlerAttacker] |= STATUS3_PHANTOM;
        break;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_clearsemiinvulnerablebit(void)
{
    switch (gCurrentMove)
    {
    case MOVE_FLY:
    case MOVE_BOUNCE:
        gStatuses3[gBattlerAttacker] &= ~STATUS3_ON_AIR;
        break;
    case MOVE_DIG:
        gStatuses3[gBattlerAttacker] &= ~STATUS3_UNDERGROUND;
        break;
    case MOVE_DIVE:
        gStatuses3[gBattlerAttacker] &= ~STATUS3_UNDERWATER;
        break;    case MOVE_SHADOW_FORCE: // Moemon Kai
        gStatuses3[gBattlerAttacker] &= ~STATUS3_PHANTOM;
        break;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_setminimize(void)
{
    if (gHitMarker & HITMARKER_OBEYS)
        gStatuses3[gBattlerAttacker] |= STATUS3_MINIMIZED;

    gBattlescriptCurrInstr++;
}

static void Cmd_sethail(void)
{
    if (gBattleWeather & B_WEATHER_HAIL)
    {
        gMoveResultFlags |= MOVE_RESULT_MISSED;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_WEATHER_FAILED;
    }
    else
    {
        gBattleWeather = B_WEATHER_HAIL_TEMPORARY;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STARTED_HAIL;
        gWishFutureKnock.weatherDuration = MP_Gen4_WeatherTurns(gBattlerAttacker, HOLD_EFFECT_ICY_ROCK);
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_trymemento(void)
{
    if (gBattleMons[gBattlerTarget].statStages[STAT_ATK] == MIN_STAT_STAGE
        && gBattleMons[gBattlerTarget].statStages[STAT_SPATK] == MIN_STAT_STAGE
        && gBattleCommunication[MISS_TYPE] != B_MSG_PROTECTED)
    {
        // Failed, unprotected target already has minimum Attack and Special Attack.
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        // Success, drop user's HP bar to 0
        gActiveBattler = gBattlerAttacker;
        gBattleMoveDamage = gBattleMons[gActiveBattler].hp;
        BtlController_EmitHealthBarUpdate(B_COMM_TO_CONTROLLER, INSTANT_HP_BAR_DROP);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

// Follow Me
static void Cmd_setforcedtarget(void)
{
    gSideTimers[GetBattlerSide(gBattlerAttacker)].followmeTimer = 1;
    gSideTimers[GetBattlerSide(gBattlerAttacker)].followmeTarget = gBattlerAttacker;
    gBattlescriptCurrInstr++;
}

static void Cmd_setcharge(void)
{
    gStatuses3[gBattlerAttacker] |= STATUS3_CHARGED_UP;
    gDisableStructs[gBattlerAttacker].chargeTimer = 2;
    gDisableStructs[gBattlerAttacker].chargeTimerStartValue = 2;
    gBattlescriptCurrInstr++;
}

// Nature Power
static void Cmd_callenvironmentattack(void)
{
    gHitMarker &= ~HITMARKER_ATTACKSTRING_PRINTED;
    gCurrentMove = sNaturePowerMoves[gBattleEnvironment];
    gBattlerTarget = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
    BattleScriptPush(gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect]);
    gBattlescriptCurrInstr++;
}

// Refresh
static void Cmd_cureifburnedparalyzedorpoisoned(void)
{
    if (gBattleMons[gBattlerAttacker].status1 & (STATUS1_POISON | STATUS1_BURN | STATUS1_PARALYSIS | STATUS1_TOXIC_POISON))
    {
        gBattleMons[gBattlerAttacker].status1 = 0;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        gActiveBattler = gBattlerAttacker;
        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].status1), &gBattleMons[gActiveBattler].status1);
        MarkBattlerForControllerExec(gActiveBattler);
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_settorment(void)
{
    if (gBattleMons[gBattlerTarget].status2 & STATUS2_TORMENT)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gBattleMons[gBattlerTarget].status2 |= STATUS2_TORMENT;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_jumpifnodamage(void)
{
    if (gProtectStructs[gBattlerAttacker].physicalDmg || gProtectStructs[gBattlerAttacker].specialDmg)
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    else
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
}

static void Cmd_settaunt(void)
{
    if (gDisableStructs[gBattlerTarget].tauntTimer == 0)
    {
        gDisableStructs[gBattlerTarget].tauntTimer = 2;
        gDisableStructs[gBattlerTarget].tauntTimer2 = 2;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_trysethelpinghand(void)
{
    gBattlerTarget = GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(gBattlerAttacker)));
    // Moemon Co-op: in a Triple Battle the ally the player picked (or the first one up)
    if (IS_TRIPLE_BATTLE())
    {
        u8 b, chosen = *(gBattleStruct->moveTarget + gBattlerAttacker);
        if (chosen < gBattlersCount && chosen != gBattlerAttacker && GetBattlerSide(chosen) == GetBattlerSide(gBattlerAttacker)
         && !(gAbsentBattlerFlags & gBitTable[chosen]) && gBattleMons[chosen].hp != 0)
        {
            gBattlerTarget = chosen;
        }
        else
        {
            for (b = 0; b < gBattlersCount; b++)
            {
                if (b != gBattlerAttacker && GetBattlerSide(b) == GetBattlerSide(gBattlerAttacker)
                 && !(gAbsentBattlerFlags & gBitTable[b]) && gBattleMons[b].hp != 0 && !gProtectStructs[b].helpingHand)
                {
                    gBattlerTarget = b;
                    break;
                }
            }
        }
    }

    if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
        && !(gAbsentBattlerFlags & gBitTable[gBattlerTarget])
        && !gProtectStructs[gBattlerAttacker].helpingHand
        && !gProtectStructs[gBattlerTarget].helpingHand)
    {
        gProtectStructs[gBattlerTarget].helpingHand = 1;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

// Trick
static void Cmd_tryswapitems(void)
{
    // opponent can't swap items with player in regular battles
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER_HILL
        || (GetBattlerSide(gBattlerAttacker) == B_SIDE_OPPONENT
            && !(gBattleTypeFlags & (BATTLE_TYPE_LINK
                                  | BATTLE_TYPE_EREADER_TRAINER
                                  | BATTLE_TYPE_FRONTIER
                                  | BATTLE_TYPE_SECRET_BASE
                                  | BATTLE_TYPE_RECORDED_LINK))))
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        u8 sideAttacker = GetBattlerSide(gBattlerAttacker);
        u8 sideTarget = GetBattlerSide(gBattlerTarget);

        // you can't swap items if they were knocked off in regular battles
        if (!(gBattleTypeFlags & (BATTLE_TYPE_LINK
                             | BATTLE_TYPE_EREADER_TRAINER
                             | BATTLE_TYPE_FRONTIER
                             | BATTLE_TYPE_SECRET_BASE
                             | BATTLE_TYPE_RECORDED_LINK))
            && (gWishFutureKnock.knockedOffMons[sideAttacker] & gBitTable[gBattlerPartyIndexes[gBattlerAttacker]]
                || gWishFutureKnock.knockedOffMons[sideTarget] & gBitTable[gBattlerPartyIndexes[gBattlerTarget]]))
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
        // can't swap if two Pokémon don't have an item
        // or if either of them is an enigma berry or a mail
        else if ((gBattleMons[gBattlerAttacker].item == ITEM_NONE && gBattleMons[gBattlerTarget].item == ITEM_NONE)
                 || gBattleMons[gBattlerAttacker].item == ITEM_ENIGMA_BERRY
                 || gBattleMons[gBattlerTarget].item == ITEM_ENIGMA_BERRY
                 || IS_ITEM_MAIL(gBattleMons[gBattlerAttacker].item)
                 || IS_ITEM_MAIL(gBattleMons[gBattlerTarget].item)
                 || MP_IS_ITEM_HM(gBattleMons[gBattlerAttacker].item)   // Moemon Kai: a held HM stays put
                 || MP_IS_ITEM_HM(gBattleMons[gBattlerTarget].item))
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
        // check if ability prevents swapping
        else if (gBattleMons[gBattlerTarget].ability == ABILITY_STICKY_HOLD)
        {
            gBattlescriptCurrInstr = BattleScript_StickyHoldActivates;
            gLastUsedAbility = gBattleMons[gBattlerTarget].ability;
            RecordAbilityBattle(gBattlerTarget, gLastUsedAbility);
        }
        // took a while, but all checks passed and items can be safely swapped
        else
        {
            u16 oldItemAtk, *newItemAtk;

            newItemAtk = &gBattleStruct->changedItems[gBattlerAttacker];
            oldItemAtk = gBattleMons[gBattlerAttacker].item;
            *newItemAtk = gBattleMons[gBattlerTarget].item;

            gBattleMons[gBattlerAttacker].item = ITEM_NONE;
            gBattleMons[gBattlerTarget].item = oldItemAtk;

            gActiveBattler = gBattlerAttacker;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HELDITEM_BATTLE, 0, sizeof(*newItemAtk), newItemAtk);
            MarkBattlerForControllerExec(gBattlerAttacker);

            gActiveBattler = gBattlerTarget;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HELDITEM_BATTLE, 0, sizeof(gBattleMons[gBattlerTarget].item), &gBattleMons[gBattlerTarget].item);
            MarkBattlerForControllerExec(gBattlerTarget);

            *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gBattlerTarget]) + 0) = 0;
            *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gBattlerTarget]) + 1) = 0;

            *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gBattlerAttacker]) + 0) = 0;
            *(u8 *)((u8 *)(&gBattleStruct->choicedMove[gBattlerAttacker]) + 1) = 0;

            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;

            PREPARE_ITEM_BUFFER(gBattleTextBuff1, *newItemAtk)
            PREPARE_ITEM_BUFFER(gBattleTextBuff2, oldItemAtk)

            if (oldItemAtk != ITEM_NONE && *newItemAtk != ITEM_NONE)
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ITEM_SWAP_BOTH;  // attacker's item -> <- target's item
            else if (oldItemAtk == ITEM_NONE && *newItemAtk != ITEM_NONE)
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ITEM_SWAP_TAKEN; // nothing -> <- target's item
            else
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ITEM_SWAP_GIVEN; // attacker's item -> <- nothing
        }
    }
}

// Role Play
static void Cmd_trycopyability(void)
{
    if (gBattleMons[gBattlerTarget].ability != ABILITY_NONE
        && gBattleMons[gBattlerTarget].ability != ABILITY_WONDER_GUARD)
    {
        gBattleMons[gBattlerAttacker].ability = gBattleMons[gBattlerTarget].ability;
        gLastUsedAbility = gBattleMons[gBattlerTarget].ability;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_trywish(void)
{
    switch (gBattlescriptCurrInstr[DSIZE8BIT])
    {
    case 0: // use wish
        if (gWishFutureKnock.wishCounter[gBattlerAttacker] == 0)
        {
            gWishFutureKnock.wishCounter[gBattlerAttacker] = 2;
            gWishFutureKnock.wishMonId[gBattlerAttacker] = gBattlerPartyIndexes[gBattlerAttacker];
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }
        else
        {
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
        }
        break;
    case 1: // heal effect
        PREPARE_MON_NICK_WITH_PREFIX_BUFFER(gBattleTextBuff1, gBattlerTarget, gWishFutureKnock.wishMonId[gBattlerTarget])

        gBattleMoveDamage = gBattleMons[gBattlerTarget].maxHP / 2;
        if (gBattleMoveDamage == 0)
            gBattleMoveDamage = 1;
        gBattleMoveDamage *= -1;

        if (gBattleMons[gBattlerTarget].hp == gBattleMons[gBattlerTarget].maxHP)
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;

        break;
    }
}

// Ingrain
static void Cmd_trysetroots(void)
{
    if (gStatuses3[gBattlerAttacker] & STATUS3_ROOTED)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gStatuses3[gBattlerAttacker] |= STATUS3_ROOTED;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_doubledamagedealtifdamaged(void)
{
    if ((gProtectStructs[gBattlerAttacker].physicalDmg != 0
         && gProtectStructs[gBattlerAttacker].physicalBattlerId == gBattlerTarget)
        || (gProtectStructs[gBattlerAttacker].specialDmg != 0
            && gProtectStructs[gBattlerAttacker].specialBattlerId == gBattlerTarget))
    {
        gBattleScripting.dmgMultiplier = 2;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_setyawn(void)
{
    if (gStatuses3[gBattlerTarget] & STATUS3_YAWN
        || gBattleMons[gBattlerTarget].status1 & STATUS1_ANY)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gStatuses3[gBattlerTarget] |= STATUS3_YAWN_TURN(2);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_setdamagetohealthdifference(void)
{
    if (gBattleMons[gBattlerTarget].hp <= gBattleMons[gBattlerAttacker].hp)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gBattleMoveDamage = gBattleMons[gBattlerTarget].hp - gBattleMons[gBattlerAttacker].hp;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_scaledamagebyhealthratio(void)
{
    if (gDynamicBasePower == 0)
    {
        u8 power = gBattleMoves[gCurrentMove].power;
        gDynamicBasePower = gBattleMons[gBattlerAttacker].hp * power / gBattleMons[gBattlerAttacker].maxHP;
        if (gDynamicBasePower == 0)
            gDynamicBasePower = 1;
    }
    gBattlescriptCurrInstr++;
}

// Skill Swap
static void Cmd_tryswapabilities(void)
{
    if ((gBattleMons[gBattlerAttacker].ability == ABILITY_NONE
        && gBattleMons[gBattlerTarget].ability == ABILITY_NONE)
     || gBattleMons[gBattlerAttacker].ability == ABILITY_WONDER_GUARD
     || gBattleMons[gBattlerTarget].ability == ABILITY_WONDER_GUARD
     || gMoveResultFlags & MOVE_RESULT_NO_EFFECT)
     {
         gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
     }
    else
    {
        u16 abilityAtk = gBattleMons[gBattlerAttacker].ability;
        gBattleMons[gBattlerAttacker].ability = gBattleMons[gBattlerTarget].ability;
        gBattleMons[gBattlerTarget].ability = abilityAtk;

            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_tryimprison(void)
{
    if ((gStatuses3[gBattlerAttacker] & STATUS3_IMPRISONED_OTHERS))
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        u8 battler, sideAttacker;

        sideAttacker = GetBattlerSide(gBattlerAttacker);
        PressurePPLoseOnUsingImprison(gBattlerAttacker);
        for (battler = 0; battler < gBattlersCount; battler++)
        {
            if (sideAttacker != GetBattlerSide(battler))
            {
                s32 attackerMoveId;
                for (attackerMoveId = 0; attackerMoveId < MAX_MON_MOVES; attackerMoveId++)
                {
                    s32 i;
                    for (i = 0; i < MAX_MON_MOVES; i++)
                    {
                        if (gBattleMons[gBattlerAttacker].moves[attackerMoveId] == gBattleMons[battler].moves[i]
                            && gBattleMons[gBattlerAttacker].moves[attackerMoveId] != MOVE_NONE)
                            break;
                    }
                    if (i != MAX_MON_MOVES)
                        break;
                }
                if (attackerMoveId != MAX_MON_MOVES)
                {
                    gStatuses3[gBattlerAttacker] |= STATUS3_IMPRISONED_OTHERS;
                    gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
                    break;
                }
            }
        }
        if (battler == gBattlersCount) // In Generation 3 games, Imprison fails if the user doesn't share any moves with any of the foes
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_trysetgrudge(void)
{
    if (gStatuses3[gBattlerAttacker] & STATUS3_GRUDGE)
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gStatuses3[gBattlerAttacker] |= STATUS3_GRUDGE;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_weightdamagecalculation(void)
{
    s32 i;
    for (i = 0; sWeightToDamageTable[i] != 0xFFFF; i += 2)
    {
        if (sWeightToDamageTable[i] > GetPokedexHeightWeight(SpeciesToNationalPokedexNum(gBattleMons[gBattlerTarget].species), 1))
            break;
    }

    if (sWeightToDamageTable[i] != 0xFFFF)
        gDynamicBasePower = sWeightToDamageTable[i + 1];
    else
        gDynamicBasePower = 120;

    gBattlescriptCurrInstr++;
}

static void Cmd_assistattackselect(void)
{
    s32 chooseableMovesNo = 0;
    struct Pokemon *party;
    s32 monId, moveIndex;
    u16 *validMoves = gBattleStruct->assistPossibleMoves;

    if (GET_BATTLER_SIDE(gBattlerAttacker) != B_SIDE_PLAYER)
        party = gEnemyParty;
    else
        party = gPlayerParty;

    for (monId = 0; monId < PARTY_SIZE; monId++)
    {
        if (monId == gBattlerPartyIndexes[gBattlerAttacker])
            continue;
        if (GetMonData(&party[monId], MON_DATA_SPECIES_OR_EGG) == SPECIES_NONE)
            continue;
        if (GetMonData(&party[monId], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
            continue;

        for (moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
        {
            s32 i = 0;
            u16 move = GetMonData(&party[monId], MON_DATA_MOVE1 + moveIndex);

            if (IsInvalidForSleepTalkOrAssist(move))
                continue;

            for (; sMovesForbiddenToCopy[i] != ASSIST_FORBIDDEN_END && move != sMovesForbiddenToCopy[i]; i++);

            if (sMovesForbiddenToCopy[i] != ASSIST_FORBIDDEN_END)
                continue;
            if (move == MOVE_NONE)
                continue;

            validMoves[chooseableMovesNo] = move;
            chooseableMovesNo++;
        }
    }
    if (chooseableMovesNo)
    {
        gHitMarker &= ~HITMARKER_ATTACKSTRING_PRINTED;
        gCalledMove = validMoves[((Random() & 0xFF) * chooseableMovesNo) >> 8];
        gBattlerTarget = GetMoveTarget(gCalledMove, NO_TARGET_OVERRIDE);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_trysetmagiccoat(void)
{
    gBattlerTarget = gBattlerAttacker;
    gSpecialStatuses[gBattlerAttacker].ppNotAffectedByPressure = 1;
    if (gCurrentTurnActionNumber == gBattlersCount - 1) // moves last turn
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gProtectStructs[gBattlerAttacker].bounceMove = TRUE;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

// Snatch
static void Cmd_trysetsnatch(void)
{
    gSpecialStatuses[gBattlerAttacker].ppNotAffectedByPressure = 1;
    if (gCurrentTurnActionNumber == gBattlersCount - 1) // moves last turn
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        gProtectStructs[gBattlerAttacker].stealMove = 1;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_trygetintimidatetarget(void)
{
    u8 side;

    gBattleScripting.battler = gBattleStruct->intimidateBattler;
    side = GetBattlerSide(gBattleScripting.battler);

    PREPARE_ABILITY_BUFFER(gBattleTextBuff1, gBattleMons[gBattleScripting.battler].ability)

    for (;gBattlerTarget < gBattlersCount; gBattlerTarget++)
    {
        if (GetBattlerSide(gBattlerTarget) == side)
            continue;
        if (!(gAbsentBattlerFlags & gBitTable[gBattlerTarget]))
            break;
    }

    if (gBattlerTarget >= gBattlersCount)
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
}

static void Cmd_switchoutabilities(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[1]);
    MP_Gen59_SwitchedOut(gActiveBattler);   // Moemon Kai: ZERO TO HERO

    switch (gBattleMons[gActiveBattler].ability)
    {
    case ABILITY_NATURAL_CURE:
        gBattleMons[gActiveBattler].status1 = 0;
        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE,
                                     gBitTable[*(gBattleStruct->battlerPartyIndexes + gActiveBattler)],
                                     sizeof(gBattleMons[gActiveBattler].status1),
                                     &gBattleMons[gActiveBattler].status1);
        MarkBattlerForControllerExec(gActiveBattler);
        break;
    case ABILITY_REGENERATOR:   // Moemon Kai: a third of its HP back as it leaves
        if (gBattleMons[gActiveBattler].hp != 0 && gBattleMons[gActiveBattler].hp < gBattleMons[gActiveBattler].maxHP)
        {
            u32 hp = gBattleMons[gActiveBattler].hp + gBattleMons[gActiveBattler].maxHP / 3;
            gBattleMons[gActiveBattler].hp = hp > gBattleMons[gActiveBattler].maxHP ? gBattleMons[gActiveBattler].maxHP : hp;
            BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HP_BATTLE,
                                         gBitTable[*(gBattleStruct->battlerPartyIndexes + gActiveBattler)],
                                         sizeof(gBattleMons[gActiveBattler].hp),
                                         &gBattleMons[gActiveBattler].hp);
            MarkBattlerForControllerExec(gActiveBattler);
        }
        break;
    }

    gBattlescriptCurrInstr += 2;
}

static void Cmd_jumpifhasnohp(void)
{
    gActiveBattler = GetBattlerForBattleScript(gBattlescriptCurrInstr[DSIZE8BIT]);

    if (gBattleMons[gActiveBattler].hp == 0)
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    else
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

static void Cmd_getsecretpowereffect(void)
{
    switch (gBattleEnvironment)
    {
    case BATTLE_ENVIRONMENT_GRASS:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_POISON;
        break;
    case BATTLE_ENVIRONMENT_LONG_GRASS:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_SLEEP;
        break;
    case BATTLE_ENVIRONMENT_SAND:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_ACC_MINUS_1;
        break;
    case BATTLE_ENVIRONMENT_UNDERWATER:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_DEF_MINUS_1;
        break;
    case BATTLE_ENVIRONMENT_WATER:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_ATK_MINUS_1;
        break;
    case BATTLE_ENVIRONMENT_POND:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_SPD_MINUS_1;
        break;
    case BATTLE_ENVIRONMENT_MOUNTAIN:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_CONFUSION;
        break;
    case BATTLE_ENVIRONMENT_CAVE:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_FLINCH;
        break;
    default:
        gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_PARALYSIS;
        break;
    }
    gBattlescriptCurrInstr++;
}

static void Cmd_pickup(void)
{
    s32 i;
    u16 species, heldItem;
    u16 ability;

    if (InBattlePike())
    {

    }
    else if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE)
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
            heldItem = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);

            if (GetMonData(&gPlayerParty[i], MON_DATA_ABILITY_NUM))
                ability = gSpeciesInfo[species].abilities[1];
            else
                ability = gSpeciesInfo[species].abilities[0];

            if (ability == ABILITY_PICKUP
                && species != SPECIES_NONE
                && species != SPECIES_EGG
                && heldItem == ITEM_NONE
                && (Random() % 10) == 0)
            {
                heldItem = GetBattlePyramidPickupItemId();
                SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &heldItem);
            }
        }
    }
    else
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
            heldItem = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);

            if (GetMonData(&gPlayerParty[i], MON_DATA_ABILITY_NUM))
                ability = gSpeciesInfo[species].abilities[1];
            else
                ability = gSpeciesInfo[species].abilities[0];

            if (ability == ABILITY_PICKUP
                && species != SPECIES_NONE
                && species != SPECIES_EGG
                && heldItem == ITEM_NONE
                && (Random() % 10) == 0)
            {
                s32 j;
                s32 rand = Random() % 100;
                u8 lvlDivBy10 = (GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) - 1) / 10;
                if (lvlDivBy10 > 9)
                    lvlDivBy10 = 9;

                if (rand >= 95 && rand <= 97)   // Moemon Kai: GENERATION: now and then a newer item
                {
                    static const u16 sNewer[] = {
                        ITEM_SHINY_STONE, ITEM_DUSK_STONE, ITEM_DAWN_STONE, ITEM_OVAL_STONE, ITEM_RAZOR_CLAW,
                        ITEM_RAZOR_FANG, ITEM_BIG_ROOT, ITEM_ICE_STONE, ITEM_SWEET_APPLE, ITEM_TART_APPLE,
                        ITEM_SYRUPY_APPLE, ITEM_CRACKED_POT, ITEM_UNREMARKABLE_TEACUP, ITEM_STRAWBERRY_SWEET,
                        ITEM_BERRY_SWEET, ITEM_LOVE_SWEET, ITEM_RED_NECTAR, ITEM_YELLOW_NECTAR, ITEM_PINK_NECTAR,
                        ITEM_PURPLE_NECTAR, ITEM_ABSORB_BULB, ITEM_CELL_BATTERY, ITEM_SNOWBALL, ITEM_ELECTRIC_SEED,
                        ITEM_PSYCHIC_SEED, ITEM_MISTY_SEED, ITEM_GRASSY_SEED, ITEM_FAIRY_FEATHER, ITEM_METAL_ALLOY,
                        ITEM_RARE_BONE, ITEM_ODD_KEYSTONE, ITEM_GIMMIGHOUL_COIN,
                    };
                    u16 pick[ARRAY_COUNT(sNewer)], n = 0;
                    for (j = 0; j < (int)ARRAY_COUNT(sNewer); j++)
                        if (MP_Gen_ItemAllowed(sNewer[j]) && MP_Gen_OfItem(sNewer[j]) >= 4)
                            pick[n++] = sNewer[j];
                    if (n != 0)
                    {
                        SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &pick[Random() % n]);
                        continue;
                    }
                }
                for (j = 0; j < (int)ARRAY_COUNT(sPickupProbabilities); j++)
                {
                    if (sPickupProbabilities[j] > rand)
                    {
                        SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &sPickupItems[lvlDivBy10 + j]);
                        break;
                    }
                    else if (rand == 99 || rand == 98)
                    {
                        SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &sRarePickupItems[lvlDivBy10 + (99 - rand)]);
                        break;
                    }
                }
            }
        }
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_docastformchangeanimation(void)
{
    gActiveBattler = gBattleScripting.battler;

    if (gBattleMons[gActiveBattler].status2 & STATUS2_SUBSTITUTE)
        *(&gBattleStruct->formToChangeInto) |= CASTFORM_SUBSTITUTE;

    BtlController_EmitBattleAnimation(B_COMM_TO_CONTROLLER, B_ANIM_CASTFORM_CHANGE, gBattleStruct->formToChangeInto);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr++;
}

static void Cmd_trycastformdatachange(void)
{
    u8 form;

    gBattlescriptCurrInstr++;
    form = CastformDataTypeChange(gBattleScripting.battler);
    if (form)
    {
        BattleScriptPushCursorAndCallback(BattleScript_CastformChange);
        *(&gBattleStruct->formToChangeInto) = form - 1;
    }
}

// Water and Mud Sport
static void Cmd_settypebasedhalvers(void)
{
    bool8 worked = FALSE;

    if (gBattleMoves[gCurrentMove].effect == EFFECT_MUD_SPORT)
    {
        if (!(gStatuses3[gBattlerAttacker] & STATUS3_MUDSPORT))
        {
            gStatuses3[gBattlerAttacker] |= STATUS3_MUDSPORT;
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_WEAKEN_ELECTRIC;
            worked = TRUE;
        }
    }
    else // Water Sport
    {
        if (!(gStatuses3[gBattlerAttacker] & STATUS3_WATERSPORT))
        {
            gStatuses3[gBattlerAttacker] |= STATUS3_WATERSPORT;
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_WEAKEN_FIRE;
            worked = TRUE;
        }
    }

    if (worked)
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    else
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
}

static void Cmd_setweatherballtype(void)
{
    if (WEATHER_HAS_EFFECT)
    {
        if (gBattleWeather & B_WEATHER_ANY)
            gBattleScripting.dmgMultiplier = 2;
        if (gBattleWeather & B_WEATHER_RAIN)
            *(&gBattleStruct->dynamicMoveType) = TYPE_WATER | F_DYNAMIC_TYPE_SET;
        else if (gBattleWeather & B_WEATHER_SANDSTORM)
            *(&gBattleStruct->dynamicMoveType) = TYPE_ROCK | F_DYNAMIC_TYPE_SET;
        else if (gBattleWeather & B_WEATHER_SUN)
            *(&gBattleStruct->dynamicMoveType) = TYPE_FIRE | F_DYNAMIC_TYPE_SET;
        else if (gBattleWeather & B_WEATHER_HAIL)
            *(&gBattleStruct->dynamicMoveType) = TYPE_ICE | F_DYNAMIC_TYPE_SET;
        else
            *(&gBattleStruct->dynamicMoveType) = TYPE_NORMAL | F_DYNAMIC_TYPE_SET;
    }

    gBattlescriptCurrInstr++;
}

static void Cmd_tryrecycleitem(void)
{
    u16 *usedHeldItem;

    gActiveBattler = gBattlerAttacker;
    usedHeldItem = &gBattleStruct->usedHeldItems[gActiveBattler];
    if (*usedHeldItem != ITEM_NONE && gBattleMons[gActiveBattler].item == ITEM_NONE)
    {
        gLastUsedItem = *usedHeldItem;
        *usedHeldItem = ITEM_NONE;
        gBattleMons[gActiveBattler].item = gLastUsedItem;

        BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HELDITEM_BATTLE, 0, sizeof(gBattleMons[gActiveBattler].item), &gBattleMons[gActiveBattler].item);
        MarkBattlerForControllerExec(gActiveBattler);

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_settypetoenvironment(void)
{
    if (!IS_BATTLER_OF_TYPE(gBattlerAttacker, sEnvironmentToType[gBattleEnvironment]))
    {
        SET_BATTLER_TYPE(gBattlerAttacker, sEnvironmentToType[gBattleEnvironment]);
        PREPARE_TYPE_BUFFER(gBattleTextBuff1, sEnvironmentToType[gBattleEnvironment]);

        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

// Unused
static void Cmd_pursuitdoubles(void)
{
    gActiveBattler = GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(gBattlerAttacker)));

    if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
        && !(gAbsentBattlerFlags & gBitTable[gActiveBattler])
        && gChosenActionByBattler[gActiveBattler] == B_ACTION_USE_MOVE
        && gChosenMoveByBattler[gActiveBattler] == MOVE_PURSUIT)
    {
        gActionsByTurnOrder[gActiveBattler] = B_ACTION_TRY_FINISH;
        gCurrentMove = MOVE_PURSUIT;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        gBattleScripting.animTurn = 1;
        gBattleScripting.pursuitDoublesAttacker = gBattlerAttacker;
        gBattlerAttacker = gActiveBattler;
    }
    else
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
}

static void Cmd_snatchsetbattlers(void)
{
    gEffectBattler = gBattlerAttacker;

    if (gBattlerAttacker == gBattlerTarget)
        gBattlerAttacker = gBattlerTarget = gBattleScripting.battler;
    else
        gBattlerTarget = gBattleScripting.battler;

    gBattleScripting.battler = gEffectBattler;
    gBattlescriptCurrInstr++;
}

// Brick Break
static void Cmd_removelightscreenreflect(void)
{
    u8 opposingSide = BATTLE_OPPOSITE(GetBattlerSide(gBattlerAttacker));

    if (gSideTimers[opposingSide].reflectTimer || gSideTimers[opposingSide].lightscreenTimer)
    {
        gSideStatuses[opposingSide] &= ~SIDE_STATUS_REFLECT;
        gSideStatuses[opposingSide] &= ~SIDE_STATUS_LIGHTSCREEN;
        gSideTimers[opposingSide].reflectTimer = 0;
        gSideTimers[opposingSide].lightscreenTimer = 0;
        gBattleScripting.animTurn = 1;
        gBattleScripting.animTargetsHit = 1;
    }
    else
    {
        gBattleScripting.animTurn = 0;
        gBattleScripting.animTargetsHit = 0;
    }

    gBattlescriptCurrInstr++;
}

// Moemon Kai: FireRed's ghost battle (POKéMON TOWER 6F's MAROWAK): balls are dodged (qz_specials.c sets it, the battle's
// end clears it)
bool8 gMpUncatchableWild;

static void Cmd_handleballthrow(void)
{
    u8 ballMultiplier = 0;

    if (gBattleControllerExecFlags)
        return;

    gActiveBattler = gBattlerAttacker;
    gBattlerTarget = BATTLE_OPPOSITE(gBattlerAttacker);
    // Moemon Co-op: the wild Pokémon the thrower picked. If it was caught or
    // fainted earlier this turn, the throw is called off and the ball goes back.
    if (gMpCoopWild && gMpCoopBallTarget < MAX_BATTLERS_COUNT)
    {
        gBattlerTarget = gMpCoopBallTarget;
        gMpCoopBallTarget = 0xFF;
        if (GetBattlerSide(gBattlerTarget) != B_SIDE_OPPONENT
         || (gAbsentBattlerFlags & gBitTable[gBattlerTarget]) || gBattleMons[gBattlerTarget].hp == 0)
        {
            MP_Coop_RefundBall(gBattlerAttacker, gLastUsedItem);
            gBattlescriptCurrInstr = BattleScript_MpCoopBallNoTarget;
            return;
        }
    }
    // (no target given) aim at whichever wild Pokémon is still there
    else if (gMpCoopWild && (gAbsentBattlerFlags & gBitTable[gBattlerTarget] || gBattleMons[gBattlerTarget].hp == 0))
    {
        if (IS_TRIPLE_BATTLE())
        {
            u8 b;
            for (b = 1; b < gBattlersCount; b += 2)
                if (!(gAbsentBattlerFlags & gBitTable[b]) && gBattleMons[b].hp != 0)
                    break;
            if (b < gBattlersCount)
                gBattlerTarget = b;
        }
        else
            gBattlerTarget = BATTLE_PARTNER(gBattlerTarget);
    }

    // Moemon Kai: the Shadow Pokémon the player picked for this ball (two out at once: the BAG's target picker,
    // battle_controller_player.c). If it's gone by now, the line below finds the one still out
    if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER) && !gMpCoopWild && gMpCoopBallTarget < MAX_BATTLERS_COUNT)
    {
        gBattlerTarget = gMpCoopBallTarget;
        gMpCoopBallTarget = 0xFF;
    }

    // Moemon Kai: a snag in ORRE's Double Battles: the ball goes for the Shadow Pokémon still standing, whichever side
    // of the field it's on. It went for the one straight across even when that one had fainted or wasn't a Shadow
    // Pokémon: RUI's "No, wait!" with the Shadow Pokémon right there (the user, 2026-11-11)
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER && !gMpCoopWild && !Orre_Shadow_Snaggable(gBattlerTarget))
    {
        u8 b;
        for (b = 0; b < gBattlersCount; b++)
            if (GetBattlerSide(b) == B_SIDE_OPPONENT && Orre_Shadow_Snaggable(b))
            {
                gBattlerTarget = b;
                break;
            }
    }

    sMpCatchBattler = gBattlerTarget;   // Moemon Kai: what this ball is for, until its catch is over

    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER && !gMpCoopWild && !Orre_Shadow_Snaggable(gBattlerTarget))
    {
        BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, BALL_TRAINER_BLOCK);
        MarkBattlerForControllerExec(gActiveBattler);
        // Moemon Kai: with the SNAG MACHINE in ORRE, RUI says it isn't a Shadow Pokémon
        gBattlescriptCurrInstr = Orre_Shadow_WrongSnag() ? BattleScript_OrreSnagWrong : BattleScript_TrainerBallBlock;
    }
    else if (gMpUncatchableWild)
    {
        MPNet_Log("ghost battle: the ball was dodged");
        BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, BALL_TRAINER_BLOCK);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr = BattleScript_MpBallDodged;
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_WALLY_TUTORIAL)
    {
        BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, BALL_3_SHAKES_SUCCESS);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattlescriptCurrInstr = BattleScript_WallyBallThrow;
    }
    else if (MP_LegacyBall_Kind(gLastUsedItem))
    {
        // Moemon Co-op: GENESIS / EPOCH BALL: Pokémon Red's / Crystal's own catch routine
        // (mp_legacy_balls.c), resolved once here; every game shows the caseId it sends
        u8 caseId;
        if (MP_LegacyBall_ResolveThrow(gLastUsedItem, gBattlerTarget, &caseId))
        {
            BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, BALL_3_SHAKES_SUCCESS);
            MarkBattlerForControllerExec(gActiveBattler);
            gBattlescriptCurrInstr = gMpCoopWild ? BattleScript_MpCoopBallCaught
                                   : Orre_Shadow_Snaggable(gBattlerTarget) ? BattleScript_OrreSnagged   // Moemon Kai: a snag
                                   : BattleScript_SuccessBallThrow;
            MP_Ball_SetCaught(&gEnemyParty[gBattlerPartyIndexes[gBattlerTarget]], gLastUsedItem);
            if (CalculatePlayerPartyCount() == PARTY_SIZE)
                gBattleCommunication[MULTISTRING_CHOOSER] = 0;
            else
                gBattleCommunication[MULTISTRING_CHOOSER] = 1;
        }
        else
        {
            BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, caseId);
            MarkBattlerForControllerExec(gActiveBattler);
            // the message by the shakes shown (a miss is the first one: MP_LegacyBall_String)
            gBattleCommunication[MULTISTRING_CHOOSER] = caseId == BALL_MP_MISS ? 0 : caseId;
            gBattlescriptCurrInstr = BattleScript_ShakeBallThrow;
        }
    }
    else
    {
        u32 odds;
        u16 catchRate;   // (Moemon Kai: a GREAT MARSH's / JOHTO's catch stage can take it past 255, as theirs did)

        if (gLastUsedItem == ITEM_SAFARI_BALL)
            catchRate = MP_Safari_CatchRate(gBattleMons[gBattlerTarget].species);   // Moemon Kai: the region's rules (mp_safari.c)
        else if (Orre_Shadow_Snaggable(gBattlerTarget))
            catchRate = Orre_Shadow_SnagRate(gBattlerTarget);   // Moemon Kai: Colosseum's Shadow table's own
        else
            catchRate = gSpeciesInfo[gBattleMons[gBattlerTarget].species].catchRate;
        if (gLastUsedItem != ITEM_SAFARI_BALL)
        {
            u32 Unova_PassPower_Apply(u8 kind, u32 v);   // Moemon Kai: CAPTURE POWER (src/unova/u3d_entralink.c)
            catchRate = min(255, Unova_PassPower_Apply(10, catchRate));
        }

        if (gLastUsedItem > ITEM_SAFARI_BALL)
        {
            switch (gLastUsedItem)
            {
            case ITEM_NET_BALL:
                if (IS_BATTLER_OF_TYPE(gBattlerTarget, TYPE_WATER) || IS_BATTLER_OF_TYPE(gBattlerTarget, TYPE_BUG))
                    ballMultiplier = 30;
                else
                    ballMultiplier = 10;
                break;
            case ITEM_DIVE_BALL:
                if (GetCurrentMapType() == MAP_TYPE_UNDERWATER)
                    ballMultiplier = 35;
                else
                    ballMultiplier = 10;
                break;
            case ITEM_NEST_BALL:
                if (gBattleMons[gBattlerTarget].level < 40)
                {
                    ballMultiplier = 40 - gBattleMons[gBattlerTarget].level;
                    if (ballMultiplier <= 9)
                        ballMultiplier = 10;
                }
                else
                {
                    ballMultiplier = 10;
                }
                break;
            case ITEM_REPEAT_BALL:
                if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(gBattleMons[gBattlerTarget].species), FLAG_GET_CAUGHT))
                    ballMultiplier = 30;
                else
                    ballMultiplier = 10;
                break;
            case ITEM_TIMER_BALL:
                ballMultiplier = gBattleResults.battleTurnCounter + 10;
                if (ballMultiplier > 40)
                    ballMultiplier = 40;
                break;
            case ITEM_LUXURY_BALL:
            case ITEM_PREMIER_BALL:
                ballMultiplier = 10;
                break;
            default:
                // Moemon Co-op: the special balls (LOVE, LEVEL, QUICK...)
                ballMultiplier = MP_SpecialBall_Multiplier(gLastUsedItem, gBattlerAttacker, gBattlerTarget, &catchRate);
                break;
            }
        }
        else
        {
            ballMultiplier = sBallCatchBonuses[gLastUsedItem - ITEM_ULTRA_BALL];
        }

        odds = (catchRate * ballMultiplier / 10)
            * (gBattleMons[gBattlerTarget].maxHP * 3 - gBattleMons[gBattlerTarget].hp * 2)
            / (3 * gBattleMons[gBattlerTarget].maxHP);

        if (gBattleMons[gBattlerTarget].status1 & (STATUS1_SLEEP | STATUS1_FREEZE))
            odds *= 2;
        if (gBattleMons[gBattlerTarget].status1 & (STATUS1_POISON | STATUS1_BURN | STATUS1_PARALYSIS | STATUS1_TOXIC_POISON))
            odds = (odds * 15) / 10;

        if (gLastUsedItem == ITEM_ASTRAL_BALL)
            odds = 255;   // Moemon Co-op: the ASTRAL BALL never misses and never breaks

        if (gLastUsedItem != ITEM_SAFARI_BALL)
        {
            if (gLastUsedItem == ITEM_MASTER_BALL)
            {
                gBattleResults.usedMasterBall = TRUE;
            }
            else
            {
                if (gLastUsedItem <= LAST_BALL && gBattleResults.catchAttempts[gLastUsedItem - ITEM_ULTRA_BALL] < 255)
                    gBattleResults.catchAttempts[gLastUsedItem - ITEM_ULTRA_BALL]++;
            }
        }

        if (U3D_CatchRules() && gLastUsedItem != ITEM_SAFARI_BALL && !Orre_Shadow_Snaggable(gBattlerTarget))
        {
            // Moemon Kai: UNOVA's catches are Black's (src/unova/u3d_battle.c U3D_CatchCase): a critical capture
            // shakes once
            u8 caseId = gLastUsedItem == ITEM_MASTER_BALL || gLastUsedItem == ITEM_ASTRAL_BALL ? BALL_3_SHAKES_SUCCESS
                      : U3D_CatchCase(gBattlerTarget, gLastUsedItem, catchRate, ballMultiplier);
            BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, caseId);
            MarkBattlerForControllerExec(gActiveBattler);
            if (caseId == BALL_3_SHAKES_SUCCESS || caseId == BALL_MP_CRITICAL)
            {
                gBattlescriptCurrInstr = gMpCoopWild ? BattleScript_MpCoopBallCaught : BattleScript_SuccessBallThrow;
                MP_Ball_SetCaught(&gEnemyParty[gBattlerPartyIndexes[gBattlerTarget]], gLastUsedItem);
                gBattleCommunication[MULTISTRING_CHOOSER] = CalculatePlayerPartyCount() == PARTY_SIZE ? 0 : 1;
            }
            else
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = caseId;
                gBattlescriptCurrInstr = BattleScript_ShakeBallThrow;
                if (!gMpCoopWild)
                    MP_Gen59_BallFailed(gBattlerAttacker, gLastUsedItem);   // Moemon Kai: BALL FETCH
            }
        }
        else if (odds > 254) // mon caught
        {
            BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, BALL_3_SHAKES_SUCCESS);
            MarkBattlerForControllerExec(gActiveBattler);
            gBattlescriptCurrInstr = gMpCoopWild ? BattleScript_MpCoopBallCaught
                                   : Orre_Shadow_Snaggable(gBattlerTarget) ? BattleScript_OrreSnagged   // Moemon Kai: a snag
                                   : BattleScript_SuccessBallThrow;
            MP_Ball_SetCaught(&gEnemyParty[gBattlerPartyIndexes[gBattlerTarget]], gLastUsedItem);   // Moemon Co-op: special balls

            if (CalculatePlayerPartyCount() == PARTY_SIZE)
                gBattleCommunication[MULTISTRING_CHOOSER] = 0;
            else
                gBattleCommunication[MULTISTRING_CHOOSER] = 1;
        }
        else // mon may be caught, calculate shakes
        {
            u8 shakes;

            // We have to use SAFE_DIV here, otherwise using the Master Ball crashes the game
            // The reason this happens is that in the odds calculation the 'ballMultiplier' is zero for the Master Ball
            odds = Sqrt(Sqrt(SAFE_DIV(16711680, odds)));
            odds = SAFE_DIV(1048560, odds);

            for (shakes = 0; shakes < BALL_3_SHAKES_SUCCESS && Random() < odds; shakes++);
            {
                extern u8 gMpForceShakes;   // Moemon Kai: mp forceshakes N (tests: 0-3 shakes, 4 caught)
                if (gMpForceShakes <= BALL_3_SHAKES_SUCCESS)
                    shakes = gMpForceShakes;
            }

            if (gLastUsedItem == ITEM_MASTER_BALL)
                shakes = BALL_3_SHAKES_SUCCESS; // why calculate the shakes before that check?

            BtlController_EmitBallThrowAnim(B_COMM_TO_CONTROLLER, shakes);
            MarkBattlerForControllerExec(gActiveBattler);

            if (shakes == BALL_3_SHAKES_SUCCESS) // mon caught, copy of the code above
            {
                gBattlescriptCurrInstr = gMpCoopWild ? BattleScript_MpCoopBallCaught
                                   : Orre_Shadow_Snaggable(gBattlerTarget) ? BattleScript_OrreSnagged   // Moemon Kai: a snag
                                   : BattleScript_SuccessBallThrow;
                MP_Ball_SetCaught(&gEnemyParty[gBattlerPartyIndexes[gBattlerTarget]], gLastUsedItem);   // Moemon Co-op: special balls

                if (CalculatePlayerPartyCount() == PARTY_SIZE)
                    gBattleCommunication[MULTISTRING_CHOOSER] = 0;
                else
                    gBattleCommunication[MULTISTRING_CHOOSER] = 1;
            }
            else // not caught
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = shakes;
                gBattlescriptCurrInstr = BattleScript_ShakeBallThrow;
                if (!gMpCoopWild)
                    MP_Gen59_BallFailed(gBattlerAttacker, gLastUsedItem);   // Moemon Kai: BALL FETCH
            }
        }
    }
}

// Moemon Kai: the Pokémon a ball caught is the one it was thrown at (Cmd_handleballthrow's gBattlerTarget), not
// always the one straight across from the thrower: in a Double Battle a snag aimed at the Shadow Pokémon on the other
// side handed over the one across, fainted or not, while the Shadow Pokémon was taken off the field as snagged, and
// the trainer was beaten with it never caught (the user, 2026-11-11: twice)

static u8 MpCatchBattler(void)
{
    // (kept apart from gBattlerTarget: the catch's EXP script between the throw and the hand-over points that at the
    // player's own Pokémon, and the snag then took the wrong one off the field with its effects on the player's)
    if (sMpCatchBattler < gBattlersCount && GetBattlerSide(sMpCatchBattler) != GetBattlerSide(gBattlerAttacker))
        return sMpCatchBattler;
    return BATTLE_OPPOSITE(gBattlerAttacker);
}

u8 MP_CatchBattler(void)   // (src/orre/orre_shadow.c: the snag's own steps)
{
    return MpCatchBattler();
}

static void Cmd_givecaughtmon(void)
{
    if (gMpCoopWild)
    {
        // Moemon Co-op: the catcher gets it after the battle (their real party isn't loaded now)
        struct Pokemon *mon = &gEnemyParty[gBattlerPartyIndexes[gBattlerTarget]];
        MPNet_Log("givecaughtmon: attacker %d target %d party slot %d", gBattlerAttacker, gBattlerTarget, gBattlerPartyIndexes[gBattlerTarget]);
        MP_Coop_OnWildCaught(gBattlerPartyIndexes[gBattlerAttacker], mon);
        gBattleResults.caughtMonSpecies = GetMonData(mon, MON_DATA_SPECIES, NULL);
        GetMonData(mon, MON_DATA_NICKNAME, gBattleResults.caughtMonNick);
        gBattleResults.caughtMonBall = GetMonData(mon, MON_DATA_POKEBALL, NULL);
        gBattlescriptCurrInstr++;
        return;
    }
    if (GiveMonToPlayer(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]]) != MON_GIVEN_TO_PARTY)
    {
        if (!ShouldShowBoxWasFullMessage())
        {
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SENT_SOMEONES_PC;
            StringCopy(gStringVar1, GetBoxNamePtr(VarGet(VAR_PC_BOX_TO_SEND_MON)));
            GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_NICKNAME, gStringVar2);
        }
        else
        {
            StringCopy(gStringVar1, GetBoxNamePtr(VarGet(VAR_PC_BOX_TO_SEND_MON))); // box the mon was sent to
            GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_NICKNAME, gStringVar2);
            StringCopy(gStringVar3, GetBoxNamePtr(GetPCBoxToSendMon())); //box the mon was going to be sent to
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SOMEONES_BOX_FULL;
        }

        // Change to B_MSG_SENT_LANETTES_PC or B_MSG_LANETTES_BOX_FULL
        if (FlagGet(FLAG_SYS_PC_LANETTE))
            gBattleCommunication[MULTISTRING_CHOOSER]++;
    }

    gBattleResults.caughtMonSpecies = GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_SPECIES, NULL);
    GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_NICKNAME, gBattleResults.caughtMonNick);
    gBattleResults.caughtMonBall = GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_POKEBALL, NULL);

    gBattlescriptCurrInstr++;
}

static void Cmd_trysetcaughtmondexflags(void)
{
    u16 species = GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_SPECIES, NULL);
    u32 personality = GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_PERSONALITY, NULL);

    extern bool8 gMpCatchMyDex;
    u16 nat = SpeciesToNationalPokedexNum(species);
    gMpCatchMyDex = FALSE;
    if (GetSetPokedexFlag(nat, FLAG_GET_CAUGHT) && MP_IsConnected() && !MP_DexOwn_Has(nat, TRUE))
    {
        // Moemon Co-op: a friend on the server caught one before: it goes in the player's own POKéDEX now, with its
        // message ("my MOéDEX") and page as a first catch has (the user, 2026-11-21)
        GetSetPokedexFlag(nat, FLAG_SET_CAUGHT);
        gMpCatchMyDex = TRUE;
        MPNet_Log("dex: %u into my own POKeDEX (a friend's catch before)", nat);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
    else if (GetSetPokedexFlag(nat, FLAG_GET_CAUGHT))
    {
        gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
    }
    else
    {
        HandleSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT, personality);
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
    }
}

static void Cmd_displaydexinfo(void)
{
    u16 species = GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_SPECIES, NULL);

    switch (gBattleCommunication[0])
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gBattleCommunication[0]++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            FreeAllWindowBuffers();
            gMpBattleSceneHidden = TRUE;   // Moemon Co-op: the layers drawn over the battle wait (mp.h)
            MP_LegacyAnim_ClearKept(MAX_BATTLERS_COUNT);   // Moemon Kai: a GENESIS / EPOCH BALL's caught ball faded with the scene
            // Moemon Kai: the page's words are on BG2, scrolled by the battle's VBlank: a level-up from the catch's EXP
            // (Emerald gave none) leaves the banner's scroll there and the page came out shifted and wrapped round
            gBattle_BG1_X = gBattle_BG1_Y = gBattle_BG2_X = gBattle_BG2_Y = 0;
            gBattleCommunication[TASK_ID] = DisplayCaughtMonDexPage(SpeciesToNationalPokedexNum(species),
                                                                        gBattleMons[gBattlerTarget].otId,
                                                                        gBattleMons[gBattlerTarget].personality);
            gBattleCommunication[0]++;
        }
        break;
    case 2:
        if (!gPaletteFade.active
            && gMain.callback2 == BattleMainCB2
            && !gTasks[gBattleCommunication[TASK_ID]].isActive)
        {
            SetVBlankCallback(VBlankCB_Battle);
            gBattleCommunication[0]++;
        }
        break;
    case 3:
        gMpBattleSceneHidden = FALSE;
        InitBattleBgsVideo();
        LoadBattleTextboxAndBackground();
        gBattle_BG3_X = 256;
        gBattleCommunication[0]++;
        break;
    case 4:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            BeginNormalPaletteFade(PALETTES_BG, 0, 16, 0, RGB_BLACK);
            ShowBg(0);
            ShowBg(3);
            gBattleCommunication[0]++;
        }
        break;
    case 5:
        if (!gPaletteFade.active)
            gBattlescriptCurrInstr++;
        break;
    }
}

void HandleBattleWindow(u8 xStart, u8 yStart, u8 xEnd, u8 yEnd, u8 flags)
{
    s32 destY, destX;
    u16 var = 0;

    MP_UiStyle_BattleBox(xStart, yStart, xEnd, yEnd, (flags & WINDOW_BG1) != 0, (flags & WINDOW_CLEAR) != 0);   // Moemon Kai: UI STYLE

    for (destY = yStart; destY <= yEnd; destY++)
    {
        for (destX = xStart; destX <= xEnd; destX++)
        {
            if (destY == yStart)
            {
                if (destX == xStart)
                    var = 0x1022;
                else if (destX == xEnd)
                    var = 0x1024;
                else
                    var = 0x1023;
            }
            else if (destY == yEnd)
            {
                if (destX == xStart)
                    var = 0x1028;
                else if (destX == xEnd)
                    var = 0x102A;
                else
                    var = 0x1029;
            }
            else
            {
                if (destX == xStart)
                    var = 0x1025;
                else if (destX == xEnd)
                    var = 0x1027;
                else
                    var = 0x1026;
            }

            if (flags & WINDOW_CLEAR)
                var = 0;

            if (flags & WINDOW_BG1)
                CopyToBgTilemapBufferRect_ChangePalette(1, &var, destX, destY, 1, 1, 0x11);
            else
                CopyToBgTilemapBufferRect_ChangePalette(0, &var, destX, destY, 1, 1, 0x11);
        }
    }
    // Moemon Kai: a box closed leaves the screen now, with the windows inside it (YES / NO's words stayed up as the
    // screen faded to the party, the box with them, in every UI STYLE: the clear only reached the tilemap's buffer)
    if (flags & WINDOW_CLEAR)
    {
        u8 bg = (flags & WINDOW_BG1) ? 1 : 0, w;
        for (w = 0; w < WINDOWS_MAX; w++)
        {
            const struct WindowTemplate *t = &gWindows[w].window;
            if (gWindows[w].tileData == NULL || t->bg != bg || t->width == 0
             || t->tilemapLeft <= xStart || t->tilemapLeft + t->width - 1 >= xEnd
             || t->tilemapTop <= yStart || t->tilemapTop + t->height - 1 >= yEnd)
                continue;
            ClearWindowTilemap(w);
        }
        CopyBgTilemapBufferToVram(bg);
    }
}

void BattleCreateYesNoCursorAt(u8 cursorPosition)
{
    u16 src[2];
    src[0] = 1;
    src[1] = 2;

    CopyToBgTilemapBufferRect_ChangePalette(0, src, 0x19, 9 + (2 * cursorPosition), 1, 2, 0x11);
    CopyBgTilemapBufferToVram(0);
}

void BattleDestroyYesNoCursorAt(u8 cursorPosition)
{
    u16 src[2];
    src[0] = 0x1016;
    src[1] = 0x1016;

    CopyToBgTilemapBufferRect_ChangePalette(0, src, 0x19, 9 + (2 * cursorPosition), 1, 2, 0x11);
    CopyBgTilemapBufferToVram(0);
}

static void Cmd_trygivecaughtmonnick(void)
{
    switch (gBattleCommunication[MULTIUSE_STATE])
    {
    case 0:
        MP_LegacyAnim_ClearKept(MAX_BATTLERS_COUNT);   // Moemon Kai: (no POKéDEX page: the caught ball goes here)
        HandleBattleWindow(YESNOBOX_X_Y, 0);
        BattlePutTextOnWindow(gText_BattleYesNoChoice, B_WIN_YESNO);
        gBattleCommunication[MULTIUSE_STATE]++;
        gBattleCommunication[CURSOR_POSITION] = 0;
        BattleCreateYesNoCursorAt(0);
        break;
    case 1:
        if (JOY_NEW(DPAD_UP) && gBattleCommunication[CURSOR_POSITION] != 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 0;
            BattleCreateYesNoCursorAt(0);
        }
        if (JOY_NEW(DPAD_DOWN) && gBattleCommunication[CURSOR_POSITION] == 0)
        {
            PlaySE(SE_SELECT);
            BattleDestroyYesNoCursorAt(gBattleCommunication[CURSOR_POSITION]);
            gBattleCommunication[CURSOR_POSITION] = 1;
            BattleCreateYesNoCursorAt(1);
        }
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (gBattleCommunication[CURSOR_POSITION] == 0)
            {
                gBattleCommunication[MULTIUSE_STATE]++;
                BeginFastPaletteFade(3);
            }
            else
            {
                gBattleCommunication[MULTIUSE_STATE] = 4;
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBattleCommunication[MULTIUSE_STATE] = 4;
        }
        break;
    case 2:
        if (!gPaletteFade.active)
        {
            GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_NICKNAME, gBattleStruct->caughtMonNick);
            FreeAllWindowBuffers();

            DoNamingScreen(NAMING_SCREEN_CAUGHT_MON, gBattleStruct->caughtMonNick,
                           GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_SPECIES),
                           GetMonGender(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]]),
                           GetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_PERSONALITY, NULL),
                           BattleMainCB2);

            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 3:
        if (gMain.callback2 == BattleMainCB2 && !gPaletteFade.active)
        {
            SetMonData(&gEnemyParty[gBattlerPartyIndexes[MpCatchBattler()]], MON_DATA_NICKNAME, gBattleStruct->caughtMonNick);
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        }
        break;
    case 4:
        if (CalculatePlayerPartyCount() == PARTY_SIZE)
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZEPTR;
        else
            gBattlescriptCurrInstr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT);
        break;
    }
}

static void Cmd_subattackerhpbydmg(void)
{
    gBattleMons[gBattlerAttacker].hp -= gBattleMoveDamage;
    gBattlescriptCurrInstr++;
}

static void Cmd_removeattackerstatus1(void)
{
    gBattleMons[gBattlerAttacker].status1 = 0;
    gBattlescriptCurrInstr++;
}

static void Cmd_finishaction(void)
{
    gCurrentActionFuncId = B_ACTION_FINISHED;
}

static void Cmd_finishturn(void)
{
    gCurrentActionFuncId = B_ACTION_FINISHED;
    gCurrentTurnActionNumber = gBattlersCount;
}

static void Cmd_trainerslideout(void)
{
    gActiveBattler = GetBattlerAtPosition(gBattlescriptCurrInstr[1]);
    BtlController_EmitTrainerSlideBack(B_COMM_TO_CONTROLLER);
    MarkBattlerForControllerExec(gActiveBattler);

    gBattlescriptCurrInstr += 2;
}

// Moemon Co-op: a stat move that hits several Pokémon on one side (Tail Whip, Growl,
// String Shot...) shows one stat animation over all of them and one line ("The
// party's DEFENSE was lowered!") instead of an animation and a message for each;
// the ones whose stat can't go lower get one line too. Other failures (a miss,
// PROTECT, CLEAR BODY...) still show as each target comes up.
EWRAM_DATA u8 gMpStatGroupMask = 0;           // battlers whose stat changed this move
EWRAM_DATA u8 gMpStatGroupFailMask = 0;       // battlers whose stat can't go lower
static EWRAM_DATA u8 sMpStatGroupChanger = 0;

static bool8 MpStatGroupApplies(u8 target)
{
    u8 i, alive = 0, mask = gMpStatGroupMask | gMpStatGroupFailMask;

    if (!(gBattleTypeFlags & BATTLE_TYPE_DOUBLE) || target >= gBattlersCount)
        return FALSE;
    if (!(gBattleMoves[gCurrentMove].target & (MOVE_TARGET_BOTH | MOVE_TARGET_FOES_AND_ALLY)))
        return FALSE;
    if (mask)
    {
        // only the same change on the same side joins (a Magic Coat bounce doesn't)
        if (gBattleScripting.statChanger != sMpStatGroupChanger)
            return FALSE;
        for (i = 0; i < gBattlersCount; i++)
            if ((mask & gBitTable[i]) && GetBattlerSide(i) != GetBattlerSide(target))
                return FALSE;
        return TRUE;
    }
    for (i = 0; i < gBattlersCount; i++)
        if (GetBattlerSide(i) == GetBattlerSide(target) && gBattleMons[i].hp != 0
         && !(gAbsentBattlerFlags & gBitTable[i]))
            alive++;
    return alive >= 2;
}

static u8 MpFirstOf(u8 mask, u8 *count)
{
    u8 i, first = 0xFF;
    *count = 0;
    for (i = 0; i < gBattlersCount; i++)
    {
        if (mask & gBitTable[i])
        {
            if (first == 0xFF)
                first = i;
            (*count)++;
        }
    }
    return first;
}

// mode 0 / 2: a target's stat changed / can't go lower: record it and jump, if the move groups
// mode 1: set up the shared animation and line for the changed ones (jump if none)
// mode 3: set up the line for the ones that can't go lower (jump if none)
static u8 sMpIntimMask, sMpIntimChanger;   // (INTIMIDATE's foes so far: mpstatgroup 4 / 5)

// BattleScript_MpSpreadFlush's steps (mpstatgroup 20-29): what a spread move's targets waited for, together
static void MpSpreadFlushStep(u8 mode, const u8 *jumpPtr)
{
    u8 i, b, best = 0;
    switch (mode)
    {
    case 20:   // (an own-loop move's script, EARTHQUAKE / EXPLOSION, at its end: the flush if anything waits)
        if (sMpSpread.active && sMpSpread.recMask)
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
            BattleScriptPushCursor();
            gBattlescriptCurrInstr = BattleScript_MpSpreadFlush;
            return;
        }
        break;
    case 21:   // the sound (the strongest hit's) and every hit flash at once
        if (gBattleControllerExecFlags)
            return;
        sMpSpread.flushing = TRUE;
        MPNet_Log("battle: move %u lands on %u at once (mask %x)", gCurrentMove, sMpSpread.count, sMpSpread.recMask);
        for (i = 0; i < sMpSpread.count; i++)
        {
            u8 r = sMpSpread.result[sMpSpread.order[i]];
            u8 kind = (r & MOVE_RESULT_SUPER_EFFECTIVE) ? 3 : (r & MOVE_RESULT_NOT_VERY_EFFECTIVE) ? 1 : 2;
            if (kind == 3 || (kind == 2 && best != 3) || (kind == 1 && best == 0))
                best = kind;
        }
        if (best)   // (the attacker plays it: one message a battler a step, or the link loses one)
        {
            gActiveBattler = gBattlerAttacker;
            BtlController_EmitPlaySE(B_COMM_TO_CONTROLLER, best == 3 ? SE_SUPER_EFFECTIVE : best == 1 ? SE_NOT_EFFECTIVE : SE_EFFECTIVE);
            MarkBattlerForControllerExec(gActiveBattler);
        }
        break;
    case 19:   // every hit flash at once
        if (gBattleControllerExecFlags)
            return;
        for (b = 0; b < gBattlersCount; b++)
            if (sMpSpread.hitMask & gBitTable[b])
            {
                gActiveBattler = b;
                BtlController_EmitHitAnimation(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(b);
            }
        break;
    case 22:   // every HP bar at once
        if (gBattleControllerExecFlags)
            return;
        for (i = 0; i < sMpSpread.count; i++)
        {
            b = sMpSpread.order[i];
            gActiveBattler = b;
            BtlController_EmitHealthBarUpdate(B_COMM_TO_CONTROLLER, sMpSpread.bar[b]);
            MarkBattlerForControllerExec(b);
            if (GetBattlerSide(b) == B_SIDE_PLAYER && sMpSpread.bar[b] > 0)
                gBattleResults.playerMonWasDamaged = TRUE;
        }
        break;
    case 23:   // the HP the screens keep, now the bars are down
        if (gBattleControllerExecFlags)
            return;
        for (b = 0; b < gBattlersCount; b++)
            if (sMpSpread.hpMask & gBitTable[b])
            {
                gActiveBattler = b;
                BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_HP_BATTLE, 0, sizeof(gBattleMons[b].hp), &gBattleMons[b].hp);
                MarkBattlerForControllerExec(b);
            }
        sMpSpread.hpMask = 0;
        sMpSpread.idx = 0;
        break;
    case 24:   // the next one's messages and added effect (its result and critical hit as they were); jump when done
        if (sMpSpread.idx >= sMpSpread.count)
        {
            sMpSpread.idx = 0;
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        b = sMpSpread.order[sMpSpread.idx++];
        gBattlerTarget = b;
        gMoveResultFlags = sMpSpread.result[b];
        gCritMultiplier = sMpSpread.crit[b];
        break;
    case 25:   // the fainted ones' cries at once (jump: none fainted)
        if (gBattleControllerExecFlags)
            return;
        for (b = 0; b < gBattlersCount; b++)
            if ((sMpSpread.faintMask & gBitTable[b]) && gBattleMons[b].hp == 0 && !(gAbsentBattlerFlags & gBitTable[b]))
            {
                gActiveBattler = b;
                BtlController_EmitFaintingCry(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(b);
                sMpSpread.faintShown |= gBitTable[b];
            }
        if (!sMpSpread.faintShown)
        {
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        break;
    case 26:   // ... and their faint animations at once
        if (gBattleControllerExecFlags)
            return;
        for (b = 0; b < gBattlersCount; b++)
            if (sMpSpread.faintShown & gBitTable[b])
            {
                gActiveBattler = b;
                BtlController_EmitFaintAnimation(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(b);
            }
        break;
    case 27:   // the next fainted one: its faint (the message, EXP...; its cry and animation done); jump when done
        while (sMpSpread.idx < sMpSpread.count && !(sMpSpread.faintMask & gBitTable[sMpSpread.order[sMpSpread.idx]]))
            sMpSpread.idx++;
        if (sMpSpread.idx >= sMpSpread.count)
        {
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        gBattlerTarget = sMpSpread.order[sMpSpread.idx++];
        break;
    case 28:   // done
        memset(&sMpSpread, 0, sizeof(sMpSpread));
        break;
    case 29:   // BattleScript_FaintTarget: its cry and animation were shown with the others' (jump past them)
        if (gBattlerTarget < MAX_BATTLERS_COUNT && (sMpSpread.faintShown & gBitTable[gBattlerTarget]))
        {
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        break;
    }
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}
static void Cmd_mpstatgroup(void)
{
    u8 mode = gBattlescriptCurrInstr[DSIZE8BIT];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    u8 first, count, changer = sMpStatGroupChanger, amount = GET_STAT_BUFF_VALUE(sMpStatGroupChanger);
    bool8 down = (sMpStatGroupChanger & STAT_BUFF_NEGATIVE) != 0;

    if (mode == 0 || mode == 2)
    {
        if (MpStatGroupApplies(gBattlerTarget))
        {
            if (mode == 0)
                gMpStatGroupMask |= gBitTable[gBattlerTarget];
            else
                gMpStatGroupFailMask |= gBitTable[gBattlerTarget];
            sMpStatGroupChanger = gBattleScripting.statChanger;
            gBattlescriptCurrInstr = jumpPtr;
        }
        else
        {
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        }
        return;
    }

    if (mode >= 19 && mode <= 29)
    {
        MpSpreadFlushStep(mode, jumpPtr);
        return;
    }
    if (mode == 4)
    {
        // INTIMIDATE (doubles and triples): each foe it lowers is kept; shown together after the last (mode 5)
        if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
        {
            sMpIntimMask |= gBitTable[gBattlerTarget];
            sMpIntimChanger = gBattleScripting.statChanger;
            gBattlescriptCurrInstr = jumpPtr;
        }
        else
            gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        return;
    }
    if (mode == 5)
    {
        // ... one stat animation over all of them and one line ("cuts the foes' ATTACK!"; one alone: the usual line)
        first = MpFirstOf(sMpIntimMask, &count);
        if (count == 0)
        {
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        changer = sMpIntimChanger;
        amount = GET_STAT_BUFF_VALUE(changer);
        down = (changer & STAT_BUFF_NEGATIVE) != 0;
        gBattlerTarget = first;
        gBattleScripting.statChanger = changer;
        gBattleScripting.animArg1 = GET_STAT_BUFF_ID(changer)
                                  + (down ? (amount >= 2 ? STAT_ANIM_MINUS2 : STAT_ANIM_MINUS1)
                                          : (amount >= 2 ? STAT_ANIM_PLUS2 : STAT_ANIM_PLUS1));
        gBattleScripting.animArg2 = (count > 1) ? (0x80 | sMpIntimMask) : 0;
        gBattleCommunication[MULTISTRING_CHOOSER] = count > 1 ? 0 : 1;
        MPNet_Log("battle: intimidate on %u at once (mask %x)", count, sMpIntimMask);
        sMpIntimMask = 0;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        return;
    }
    first = MpFirstOf(mode == 1 ? gMpStatGroupMask : gMpStatGroupFailMask, &count);
    if (count == 0)
    {
        if (mode == 1)
            gMpStatGroupMask = 0;
        else
            gMpStatGroupFailMask = 0;
        gBattlescriptCurrInstr = jumpPtr;
        return;
    }
    gBattlerTarget = first;
    gBattleScripting.statChanger = changer;
    PREPARE_STAT_BUFFER(gBattleTextBuff1, GET_STAT_BUFF_ID(changer));

    if (mode == 3)
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = (count > 1) ? 6 : 7;
        gMpStatGroupFailMask = 0;
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        return;
    }

    // the animation: as setgraphicalstatchangevalues, plus every battler it covers
    gBattleScripting.animArg1 = GET_STAT_BUFF_ID(changer)
                              + (down ? (amount >= 2 ? STAT_ANIM_MINUS2 : STAT_ANIM_MINUS1)
                                      : (amount >= 2 ? STAT_ANIM_PLUS2 : STAT_ANIM_PLUS1));
    gBattleScripting.animArg2 = (count > 1) ? (0x80 | gMpStatGroupMask) : 0;

    if (count > 1)
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = (down ? 0 : 2) + (amount >= 2 ? 1 : 0);
    }
    else
    {
        // only one of them changed: the usual "Foe X's DEFENSE fell!"
        u8 index = 1;
        u16 verb = down ? STRINGID_STATFELL : STRINGID_STATROSE;
        gBattleTextBuff2[0] = B_BUFF_PLACEHOLDER_BEGIN;
        if (amount >= 2)
        {
            u16 adverb = down ? STRINGID_STATHARSHLY : STRINGID_STATSHARPLY;
            gBattleTextBuff2[1] = B_BUFF_STRING;
            gBattleTextBuff2[2] = adverb;
            gBattleTextBuff2[3] = adverb >> 8;
            index = 4;
        }
        gBattleTextBuff2[index++] = B_BUFF_STRING;
        gBattleTextBuff2[index++] = verb;
        gBattleTextBuff2[index++] = verb >> 8;
        gBattleTextBuff2[index] = B_BUFF_EOS;
        gBattleCommunication[MULTISTRING_CHOOSER] = down ? 4 : 5;
    }
    gMpStatGroupMask = 0;
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

// Moemon Co-op: sandstorm / hail hit every Pokémon at once ("Everyone was buffeted by the
// sandstorm!"), their hit flashes and HP bars together; with only one hit, the usual named line.
static s32 sMpWeatherDamage[MAX_BATTLERS_COUNT];

static void Cmd_mpweathergroup(void)
{
    u8 mode = gBattlescriptCurrInstr[DSIZE8BIT];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    u8 i, battler, count = 0;

    switch (mode)
    {
    case 0: // who is hit, and how hard
        for (i = 0; i < gBattlersCount; i++)
        {
            battler = gBattlerByTurnOrder[i];
            sMpWeatherDamage[battler] = gBattleMons[battler].hp != 0 ? MpWeatherDamageFor(battler) : 0;
            if (sMpWeatherDamage[battler] != 0)
                count++;
        }
        MPNet_Log("battle: weather hits %d %s", count, count < 2 ? "(named)" : "at once");
        if (count < 2)
        {
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        break;
    case 1: // everyone hit flashes at once
    case 2: // and their HP bars go down at once
        if (gBattleControllerExecFlags)
            return;
        for (battler = 0; battler < gBattlersCount; battler++)
        {
            if (sMpWeatherDamage[battler] == 0)
                continue;
            gActiveBattler = battler;
            if (mode == 1)
            {
                BtlController_EmitHitAnimation(B_COMM_TO_CONTROLLER);
            }
            else
            {
                BtlController_EmitHealthBarUpdate(B_COMM_TO_CONTROLLER, sMpWeatherDamage[battler] <= 10000 ? sMpWeatherDamage[battler] : 10000);
                if (GetBattlerSide(battler) == B_SIDE_PLAYER)
                    gBattleResults.playerMonWasDamaged = TRUE;
            }
            MarkBattlerForControllerExec(battler);
        }
        break;
    case 3: // the gBattleCommunication'th battler in turn order: its HP data next (jump if not hit)
        battler = gBattlerByTurnOrder[gBattleCommunication[0]];
        if (sMpWeatherDamage[battler] == 0)
        {
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        gBattlerAttacker = battler;
        gBattleMoveDamage = sMpWeatherDamage[battler];
        break;
    }
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

// Moemon Co-op: a weather's "continues" line (The sunlight is strong. / The sandstorm rages. ...)
// and "Everyone was buffeted..." are shown the first time only, until that weather ends or
// another one starts
static u8 sMpWeatherLineShown;   // MpWeatherKind() of the weather whose line was shown, 0: none
static u8 sMpWeatherAllShown;    // ... whose "Everyone was ..." line was shown

static u8 MpWeatherKind(void)
{
    if (gBattleWeather & B_WEATHER_RAIN)
        return 1;
    if (gBattleWeather & B_WEATHER_SANDSTORM)
        return 2;
    if (gBattleWeather & B_WEATHER_SUN)
        return 3;
    if (gBattleWeather & B_WEATHER_HAIL)
        return 4;
    return 0;
}

void MP_Battle_ResetWeatherLines(void)
{
    sMpWeatherLineShown = sMpWeatherAllShown = 0;
}

static void Cmd_mpweathermsg(void)
{
    u8 mode = gBattlescriptCurrInstr[DSIZE8BIT];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);

    u8 *shown = (mode == 2) ? &sMpWeatherAllShown : &sMpWeatherLineShown;

    if (mode == 1)
    {
        sMpWeatherLineShown = sMpWeatherAllShown = 0;
    }
    else if (MpWeatherKind() != 0 && *shown == MpWeatherKind())
    {
        MPNet_Log("battle: weather %d %s already shown", MpWeatherKind(), mode == 2 ? "everyone line" : "line");
        gBattlescriptCurrInstr = jumpPtr;
        return;
    }
    else
    {
        *shown = MpWeatherKind();
    }
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

// Moemon Co-op (master): friends joining a battle in progress come in (BattleScript_MpJoinEntrance, mp_join.c)
static void Cmd_mpjoin(void)
{
    u8 mode = gBattlescriptCurrInstr[DSIZE8BIT];
    const u8 *jumpPtr = T2_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);

    if (gBattleControllerExecFlags)
        return;
    switch (mode)
    {
    case MPJOIN_NEXT_PLAYER:
    case MPJOIN_NEXT_FOE:
        if (!MP_Join_NextEntering(mode == MPJOIN_NEXT_FOE))
        {
            gBattlescriptCurrInstr = jumpPtr;
            return;
        }
        break;
    case MPJOIN_TRAINER_PIC:
        gActiveBattler = gBattleScripting.battler;
        BtlController_EmitDrawTrainerPic(B_COMM_TO_CONTROLLER);
        MarkBattlerForControllerExec(gActiveBattler);
        break;
    case MPJOIN_BALL_THROW:
        gActiveBattler = gBattleScripting.battler;
        gAbsentBattlerFlags &= ~gBitTable[gActiveBattler];   // (switchinanim does this for the others)
        BtlController_EmitIntroTrainerBallThrow(B_COMM_TO_CONTROLLER);
        MarkBattlerForControllerExec(gActiveBattler);
        break;
    }
    gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
}

// Moemon Co-op (master): wait while every player goes through their stat boxes and
// moves to forget (MP_Coop_StartResolveTask on each game), then give the chosen
// moves and show one line for all the moves learned this round.
static void Cmd_mpcoopresolve(void)
{
    u8 i, b;

    if (gBattleScripting.learnMoveState == 0)
    {
        if (!MP_Coop_ResolveAny())
        {
            gBattlescriptCurrInstr++;
            return;
        }
        MP_Coop_ResolveStart();
        gBattleScripting.learnMoveState = 1;
        return;
    }
    if (MP_Coop_ResolveWaiting())
        return;
    gBattleScripting.learnMoveState = 0;
    for (i = 0; i < MP_Coop_ResolveLearnCount(); i++)
    {
        u8 slot;
        u16 move;
        u8 pos = MP_Coop_ResolveLearn(i, &slot, &move);
        if (pos >= MAX_MON_MOVES || slot >= PARTY_SIZE)
        {
            MPNet_Log("co-op levels: slot %d kept its moves (no %d)", slot, move);
            continue;
        }
        RemoveMonPPBonus(&gPlayerParty[slot], pos);
        SetMonMoveSlot(&gPlayerParty[slot], move, pos);
        for (b = 0; b < gBattlersCount; b++)
        {
            if (GetBattlerSide(b) == B_SIDE_PLAYER && gBattlerPartyIndexes[b] == slot && MOVE_IS_PERMANENT(b, pos))
            {
                RemoveBattleMonPPBonus(&gBattleMons[b], pos);
                SetBattleMonMoveSlot(&gBattleMons[b], move, pos);
            }
        }
        MPNet_Log("co-op levels: slot %d forgot move slot %d for %d", slot, pos, move);
        sMpLearnMoves[slot] = move;
        sMpLearnMask |= gBitTable[slot];
    }
    if (sMpLearnMask == 0)
    {
        gBattlescriptCurrInstr++;
        return;
    }
    // moves in buffer 1 (u16 per slot), who learned in buffer 2: each screen words it
    for (i = 0; i < PARTY_SIZE; i++)
    {
        gBattleTextBuff1[i * 2] = sMpLearnMoves[i];
        gBattleTextBuff1[i * 2 + 1] = sMpLearnMoves[i] >> 8;
    }
    gBattleTextBuff2[0] = sMpLearnMask;
    sMpLearnMask = 0;
    gBattlescriptCurrInstr = BattleScript_MpCoopLearnedAll;   // returns where state 15 left off
}

// Moemon Co-op (every game): this player's own level-up stat boxes, then for each
// move that needs one forgotten "can't learn more than four moves", delete one?,
// the summary screen, "stop trying to teach it?" - as in a single battle - while
// the other players do theirs. The answers go to the master (Cmd_mpcoopresolve).
static const u8 sText_MpLearnTrying[] = _("{STR_VAR_1} is trying to\nlearn {STR_VAR_2}.");
static const u8 sText_MpLearnFull[] = _("But {STR_VAR_1} can't learn\nmore than four moves.");
static const u8 sText_MpLearnDelete[] = _("Delete a move to make\nroom for {STR_VAR_2}?");
static const u8 sText_MpLearnStop[] = _("Stop trying to teach\n{STR_VAR_2}?");
static const u8 sText_MpLearnHm[] = _("HM moves can't be\nforgotten now.");
static const u8 sText_MpLearnForgot[] = _("{STR_VAR_1} forgot {STR_VAR_3}\nand learned {STR_VAR_2}!");
static const u8 sText_MpLearnNot[] = _("{STR_VAR_1} did not learn\n{STR_VAR_2}.");
static const u8 sText_MpLearnWaiting[] = _("Waiting for the others…");

#define MP_RESOLVE_MAX 12
static EWRAM_DATA struct
{
    u8 nBox, nLearn;
    u8 boxSlot[PARTY_SIZE];
    u16 before[PARTY_SIZE][NUM_STATS];
    u8 learnSlot[MP_RESOLVE_MAX];
    u16 learnMove[MP_RESOLVE_MAX];
    u8 answer[MP_RESOLVE_MAX];
    u8 hidden;   // our side's healthboxes hidden meanwhile (in triples they'd cover the boxes)
} sMpRes = {0};

// The level-up box and the YES/NO box sit where our side's healthboxes are
static void MpResHideHealthboxes(void)
{
    u8 b;
    for (b = 0; b < gBattlersCount; b++)
    {
        if (GetBattlerSide(b) != B_SIDE_PLAYER || gSprites[gHealthboxSpriteIds[b]].invisible)
            continue;
        sMpRes.hidden |= gBitTable[b];
        SetHealthboxSpriteInvisible(gHealthboxSpriteIds[b]);
    }
}

static void MpResShowHealthboxes(void)
{
    u8 b;
    for (b = 0; b < gBattlersCount; b++)
        if (sMpRes.hidden & gBitTable[b])
            SetHealthboxSpriteVisible(gHealthboxSpriteIds[b]);
    sMpRes.hidden = 0;
}

#define tState  data[0]
#define tTimer  data[1]
#define tCursor data[2]
#define tIndex  data[3]

enum
{
    MPR_WAIT, MPR_BOX, MPR_BOX_RUN, MPR_LEARN, MPR_FULL, MPR_DELETE, MPR_YESNO, MPR_FADE, MPR_SUMMARY,
    MPR_MSG, MPR_STOP_YESNO, MPR_NEXT, MPR_DONE,
};

static void MpResPrint(const u8 *text, u8 slot, u16 move, u16 oldMove)
{
    GetMonData(&gPlayerParty[slot], MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    StringCopy(gStringVar2, gMoveNames[move < MOVES_COUNT ? move : 0]);
    StringCopy(gStringVar3, gMoveNames[oldMove < MOVES_COUNT ? oldMove : 0]);
    StringExpandPlaceholders(gDisplayedStringBattle, text);
    BattlePutTextOnWindow(gDisplayedStringBattle, B_WIN_MSG);
}

// 0 nothing yet, 1 yes, 2 no
static u8 MpResYesNo(s16 *data)
{
    if (tTimer == 0)
    {
        if (IsTextPrinterActive(B_WIN_MSG))
            return 0;
        HandleBattleWindow(YESNOBOX_X_Y, 0);
        BattlePutTextOnWindow(gText_BattleYesNoChoice, B_WIN_YESNO);
        tCursor = 0;
        BattleCreateYesNoCursorAt(0);
        tTimer = 1;
        return 0;
    }
    if (JOY_NEW(DPAD_UP) && tCursor != 0)
    {
        PlaySE(SE_SELECT);
        BattleDestroyYesNoCursorAt(tCursor);
        tCursor = 0;
        BattleCreateYesNoCursorAt(0);
    }
    if (JOY_NEW(DPAD_DOWN) && tCursor == 0)
    {
        PlaySE(SE_SELECT);
        BattleDestroyYesNoCursorAt(tCursor);
        tCursor = 1;
        BattleCreateYesNoCursorAt(1);
    }
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        u8 answer = (JOY_NEW(A_BUTTON) && tCursor == 0) ? 1 : 2;
        PlaySE(SE_SELECT);
        HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);
        tTimer = 0;
        return answer;
    }
    return 0;
}

// a message, then the next state after a button (or a moment)
static void MpResMessage(s16 *data, const u8 *text, u8 slot, u16 move, u16 oldMove, u8 next)
{
    MpResPrint(text, slot, move, oldMove);
    tTimer = 0;
    data[4] = next;
    tState = MPR_MSG;
}

static void Task_MpCoopResolve(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 slot = sMpRes.learnSlot[tIndex];
    u16 move = sMpRes.learnMove[tIndex];

    if (!gMpCoopBattle || !gMain.inBattle)
    {
        DestroyTask(taskId);
        return;
    }
    // hidden from the first box to the end (the summary screen's return shows them again)
    if (tState != MPR_WAIT && tState != MPR_DONE && gMain.callback2 == BattleMainCB2)
        MpResHideHealthboxes();
    switch (tState)
    {
    case MPR_WAIT:   // the "grew to LV." line is still showing here
        if (gMain.callback2 != BattleMainCB2 || IsTextPrinterActive(B_WIN_MSG))
            tTimer = 0;
        else if (++tTimer >= 16)
        {
            tIndex = 0;
            tState = MPR_BOX;
        }
        break;
    case MPR_BOX:
        if (tIndex >= sMpRes.nBox)
        {
            tIndex = 0;
            tState = MPR_LEARN;
            break;
        }
        gBattleStruct->expGetterMonId = sMpRes.boxSlot[tIndex];
        memcpy(gBattleResources->beforeLvlUp->stats, sMpRes.before[tIndex], sizeof(sMpRes.before[0]));
        gBattleScripting.drawlvlupboxState = 0;
        tState = MPR_BOX_RUN;
        // fall through
    case MPR_BOX_RUN:
    {
        // the battle script's own stat box, run here (the host's script is waiting meanwhile)
        static const u8 sDone[2] = {0};
        const u8 *saved = gBattlescriptCurrInstr;
        bool8 done;
        gBattlescriptCurrInstr = sDone;
        Cmd_drawlvlupbox();
        done = (gBattlescriptCurrInstr != sDone);
        gBattlescriptCurrInstr = saved;
        if (done)
        {
            tIndex++;
            tState = MPR_BOX;
        }
        break;
    }
    case MPR_LEARN:
        if (tIndex >= sMpRes.nLearn)
        {
            tState = MPR_DONE;
            break;
        }
        sMpRes.answer[tIndex] = 0xFF;
        MpResMessage(data, sText_MpLearnTrying, slot, move, 0, MPR_FULL);
        break;
    case MPR_FULL:
        MpResMessage(data, sText_MpLearnFull, slot, move, 0, MPR_DELETE);
        break;
    case MPR_DELETE:
        MPNet_Log("co-op levels: delete a move for %d?", move);
        MpResPrint(sText_MpLearnDelete, slot, move, 0);
        tTimer = 0;
        tState = MPR_YESNO;
        break;
    case MPR_YESNO:
        switch (MpResYesNo(data))
        {
        case 1:
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            tState = MPR_FADE;
            break;
        case 2:
            MPNet_Log("co-op levels: stop teaching %d?", move);
            MpResPrint(sText_MpLearnStop, slot, move, 0);
            tState = MPR_STOP_YESNO;
            break;
        }
        break;
    case MPR_FADE:
        if (!gPaletteFade.active)
        {
            FreeAllWindowBuffers();
            ShowSelectMovePokemonSummaryScreen(gPlayerParty, slot, gPlayerPartyCount - 1, ReshowBattleScreenAfterMenu, move);
            tState = MPR_SUMMARY;
        }
        break;
    case MPR_SUMMARY:
        if (!gPaletteFade.active && gMain.callback2 == BattleMainCB2)
        {
            u8 pos = GetMoveSlotToReplace();
            if (pos >= MAX_MON_MOVES)
            {
                MPNet_Log("co-op levels: stop teaching %d?", move);
                MpResPrint(sText_MpLearnStop, slot, move, 0);
                tTimer = 0;
                tState = MPR_STOP_YESNO;
            }
            else if (FALSE)   // Moemon Kai: HM moves can be forgotten
            {
                MpResMessage(data, sText_MpLearnHm, slot, move, 0, MPR_DELETE);
            }
            else
            {
                u16 oldMove = GetMonData(&gPlayerParty[slot], MON_DATA_MOVE1 + pos);
                sMpRes.answer[tIndex] = pos;
                MPNet_Log("co-op levels: forgets move slot %d for %d", pos, move);
                if (!MP_Coop_IsMaster())
                {
                    // our copy too (the master's party, sent after the battle, says the same)
                    RemoveMonPPBonus(&gPlayerParty[slot], pos);
                    SetMonMoveSlot(&gPlayerParty[slot], move, pos);
                }
                MpResMessage(data, sText_MpLearnForgot, slot, move, oldMove, MPR_NEXT);
            }
        }
        break;
    case MPR_STOP_YESNO:
        switch (MpResYesNo(data))
        {
        case 1:
            MPNet_Log("co-op levels: did not learn %d", move);
            MpResMessage(data, sText_MpLearnNot, slot, move, 0, MPR_NEXT);
            break;
        case 2:
            tState = MPR_DELETE;
            break;
        }
        break;
    case MPR_MSG:
        if (!IsTextPrinterActive(B_WIN_MSG) && (JOY_NEW(A_BUTTON | B_BUTTON) || ++tTimer >= 50))
            tState = data[4];
        break;
    case MPR_NEXT:
        tIndex++;
        tState = MPR_LEARN;
        break;
    case MPR_DONE:
        MpResShowHealthboxes();
        if (!MP_Coop_IsMaster())
            BattlePutTextOnWindow(sText_MpLearnWaiting, B_WIN_MSG);   // the host's next line replaces it
        MP_Coop_ResolveFinished(sMpRes.answer, sMpRes.nLearn);
        DestroyTask(taskId);
        break;
    }
}

void MP_Coop_StartResolveTask(u8 nBox, const u8 *boxSlot, const u16 (*before)[6], u8 nLearn, const u8 *learnSlot, const u16 *learnMove)
{
    u8 taskId, i;
    if (FuncIsActiveTask(Task_MpCoopResolve))
        DestroyTask(FindTaskIdByFunc(Task_MpCoopResolve));
    MpResShowHealthboxes();
    if (nBox > PARTY_SIZE)
        nBox = PARTY_SIZE;
    if (nLearn > MP_RESOLVE_MAX)
        nLearn = MP_RESOLVE_MAX;
    sMpRes.nBox = 0;
    for (i = 0; i < nBox; i++)
    {
        if (boxSlot[i] >= PARTY_SIZE)
            continue;
        sMpRes.boxSlot[sMpRes.nBox] = boxSlot[i];
        memcpy(sMpRes.before[sMpRes.nBox], before[i], sizeof(sMpRes.before[0]));
        sMpRes.nBox++;
    }
    sMpRes.nLearn = nLearn;
    for (i = 0; i < nLearn; i++)
    {
        sMpRes.learnSlot[i] = learnSlot[i] < PARTY_SIZE ? learnSlot[i] : 0;
        sMpRes.learnMove[i] = learnMove[i];
        sMpRes.answer[i] = 0xFF;
    }
    taskId = CreateTask(Task_MpCoopResolve, 1);
    gTasks[taskId].tState = MPR_WAIT;
    gTasks[taskId].tTimer = 0;
    gTasks[taskId].tIndex = 0;
}

bool8 MP_Coop_ResolveTaskActive(void)
{
    return FuncIsActiveTask(Task_MpCoopResolve);
}

#undef tState
#undef tTimer
#undef tCursor
#undef tIndex

// Moemon Kai: "gen4 MODE, ptr": Gen 4's effects (battle_gen4.c). 0 = go on, 1 = jump to ptr, 2 = the mode moved the script
static void Cmd_gen4(void)
{
    u8 mode = gBattlescriptCurrInstr[DSIZE8BIT];
    const u8 *ptr = T1_READ_PTR(gBattlescriptCurrInstr + DSIZE8BIT + DSIZE8BIT);
    switch (MP_Gen4_Command(mode))
    {
    case 0:
        gBattlescriptCurrInstr += DSIZE8BIT + DSIZE8BIT + DSIZEPTR;
        break;
    case 1:
        gBattlescriptCurrInstr = ptr;
        break;
    }
}
