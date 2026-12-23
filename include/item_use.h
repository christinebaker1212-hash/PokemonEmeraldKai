#ifndef GUARD_ITEM_USE_H
#define GUARD_ITEM_USE_H

void ItemUseOutOfBattle_Mail(u8 taskId);
void ItemUseOutOfBattle_Bike(u8 taskId);
void ItemUseOutOfBattle_Rod(u8 taskId);
void ItemUseOutOfBattle_Itemfinder(u8 var);
void ItemUseOutOfBattle_VsSeeker(u8 taskId);   // Moemon Kai
void ItemUseOutOfBattle_BattleFlag(u8 taskId);
void ItemUseOutOfBattle_PokeblockCase(u8 taskId);
void ItemUseOutOfBattle_Journal(u8 taskId);   // Moemon Kai: SINNOH's JOURNAL (src/sinnoh/s3d_journal.c)
void ItemUseOutOfBattle_TownMap(u8 taskId);
void ItemUseOutOfBattle_CandyJar(u8 taskId);
void ItemUseOutOfBattle_Poketch(u8 taskId);   // Moemon Kai
void ItemUseOutOfBattle_Honey(u8 taskId);     // Moemon Kai
void ItemUseOutOfBattle_PokeRadar(u8 taskId); // Moemon Kai
void ItemUseOutOfBattle_Moenav(u8 taskId);    // Moemon Kai
void ItemUseOutOfBattle_Pokegear(u8 taskId);  // Moemon Kai: JOHTO's POKéGEAR (mp_pokegear.c)
void ItemUseOutOfBattle_CardCase(u8 taskId);
void ItemUseOutOfBattle_CoinCase(u8 taskId);
void ItemUseOutOfBattle_PowderJar(u8 taskId);
void ItemUseOutOfBattle_WailmerPail(u8 taskId);
void ItemUseOutOfBattle_Medicine(u8 taskId);
void ItemUseOutOfBattle_ReduceEV(u8 taskId);
void ItemUseOutOfBattle_SacredAsh(u8 taskId);
void ItemUseOutOfBattle_PPRecovery(u8 taskId);
void ItemUseOutOfBattle_PPUp(u8 taskId);
void ItemUseOutOfBattle_RareCandy(u8 taskId);
void ItemUseOutOfBattle_OrreScent(u8 taskId);   // Moemon Kai: ORRE's SCENTS and keys (src/orre/orre_items.c)
void ItemUseOutOfBattle_OrreKey(u8 taskId);
void ItemUseOutOfBattle_TMHM(u8 taskId);
void ItemUseOutOfBattle_Repel(u8 taskId);
void ItemUseOutOfBattle_EscapeRope(u8 taskId);
void ItemUseOutOfBattle_ExplorerKit(u8 taskId);   // Moemon Kai: SINNOH's Underground
void ItemUseOutOfBattle_BlackWhiteFlute(u8 taskId);
void ItemUseOutOfBattle_EvolutionStone(u8 taskId);
void ItemUseOutOfBattle_Gracidea(u8 taskId);   // Moemon Kai: SHAYMIN's Sky Forme (src/mp/mp_forms.c)
void ItemUseOutOfBattle_Berry(u8 taskId);
void ItemUseOutOfBattle_EnigmaBerry(u8 taskId);
void ItemUseOutOfBattle_CannotUse(u8 taskId);
void ItemUseInBattle_PokeBall(u8 taskId);
void ItemUseInBattle_StatIncrease(u8 taskId);
void ItemUseInBattle_Medicine(u8 taskId);
void ItemUseInBattle_PPRecovery(u8 taskId);
void ItemUseInBattle_Escape(u8 taskId);
void ItemUseInBattle_EnigmaBerry(u8 taskId);
void Task_UseDigEscapeRopeOnField(u8 taskId);
bool8 CanUseDigOrEscapeRopeOnCurMap(void);
u8 CheckIfItemIsTMHMOrEvolutionStone(u16 itemId);

enum ItemTMHMOrEvolutionStone
{
    ITEM_IS_OTHER,
    ITEM_IS_TM_HM,
    ITEM_IS_EVOLUTION_STONE,
};

#endif // GUARD_ITEM_USE_H
