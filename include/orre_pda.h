#ifndef GUARD_ORRE_PDA_H
#define GUARD_ORRE_PDA_H

// ORRE's P·DA: its own screen (src/orre/orre_pda.c) and what it keeps (a chunk of "<save>.orre", orre_shadow.c)
#include "main.h"

void Orre_Pda_Open(MainCallback back);           // the screen, once the field has faded out; BACK when it's closed
void CB2_Orre_Pda(void);                         // (START > P·DA)

// what the Snag List and the Strategy Memo know
void Orre_Pda_ShadowKnown(u8 id);                // something new about Shadow POKéMON ID (its row is yellow until read)
void Orre_Pda_ShadowAt(u8 id);                   // it was met or snagged on this map
void Orre_Pda_ShadowTrainer(u8 id, u16 trainer); // a newer generation's: whose it was (Colosseum's trainer)
void Orre_Pda_Met(u16 species);                  // a POKéMON met in ORRE (pokemon.c HandleSetPokedexFlag)
bool8 Orre_Pda_MemoData(void);                    // the memo's data brought up to date (Colosseum's native 189)
void Orre_Pda_DebugPlace(u8 id, u8 place);       // (`mp shadow known`)
u32 Orre_Pda_Tone(void);                         // the Alert Tone's sound

const void *Orre_Pda_State(u32 *size);
void Orre_Pda_Load(const void *data, u32 size);  // DATA NULL: a save without it

// the mailbox (orre_mail.c), newest first or as sorted there
struct OrreMailRow
{
    u32 sender, subject, words;   // (messages)
    u8 photo, slot;
    bool8 read;
};
u32 Orre_Mail_Rows(struct OrreMailRow *out, u32 max);   // oldest first
void Orre_Mail_Read(u8 slot);
bool8 Orre_Mail_Photo(u8 number, u16 *out);             // 128x96, bit 15 set

// (orre_shadow.c) flags: 1 snagged, 2 purified, 4 met; FALSE when nothing is kept of it
bool8 Orre_Shadow_Known(u8 id, u8 *flags, bool8 *who, u32 *personality);
// (orre_battle.c) a Colosseum trainer's kind and name; FALSE: no such trainer
bool8 Orre_ColoTrainerName(u16 trainer, u8 *kind, u8 *name, u32 size);

#endif
