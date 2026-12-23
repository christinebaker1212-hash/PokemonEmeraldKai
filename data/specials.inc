	.macro def_special ptr:req, waitstate=0
	.if ALLOCATE_SPECIAL_TABLE
	.global SPECIAL_\ptr
	.set SPECIAL_\ptr, __special__
	ptrvalue \ptr
	.endif
	.set SPECIAL_WAITSTATE_\ptr, \waitstate
	.set __special__, __special__ + 1
	.endm

.set __special__, 0
.if ALLOCATE_SPECIAL_TABLE
		.align 2
gSpecials::
.endif
	def_special HealPlayerParty
	def_special SetCableClubWarp
	def_special DoCableClubWarp, waitstate=1
	def_special ReturnFromLinkRoom, waitstate=1
	def_special CleanupLinkRoomState
	def_special ExitLinkRoom
	def_special SetPlayerSecretBase
	def_special CheckPlayerHasSecretBase
	def_special EnterSecretBase
	def_special ClearAndLeaveSecretBase
	def_special MoveOutOfSecretBase
	def_special IsCurSecretBaseOwnedByAnotherPlayer
	def_special GetCurSecretBaseRegistrationValidity
	def_special ToggleCurSecretBaseRegistry
	def_special ShowSecretBaseDecorationMenu
	def_special ShowSecretBaseRegistryMenu
	def_special PrepSecretBaseBattleFlags
	def_special GetSecretBaseOwnerAndState
	def_special InitSecretBaseDecorationSprites
	def_special SetDecoration
	def_special GetObjectEventLocalIdByFlag
	def_special GetSecretBaseTypeInFrontOfPlayer
	def_special SetSecretBaseOwnerGfxId
	def_special PutAwayDecorationIteration
	def_special EnterNewlyCreatedSecretBase, waitstate=1
	def_special SetBattledOwnerFromResult
	def_special DoSecretBasePCTurnOffEffect
	def_special RecordMixingPlayerSpotTriggered, waitstate=1
	def_special TryBattleLinkup, waitstate=1
	def_special TryTradeLinkup, waitstate=1
	def_special TryRecordMixLinkup, waitstate=1
	def_special ValidateMixingGameLanguage, waitstate=1
	def_special CloseLink
	def_special ColosseumPlayerSpotTriggered, waitstate=1
	def_special PlayerEnteredTradeSeat, waitstate=1
	def_special Script_StartWiredTrade
	def_special CableClubSaveGame
	def_special TryBerryBlenderLinkup, waitstate=1
	def_special GetLinkPartnerNames
	def_special SpawnLinkPartnerObjectEvent
	def_special SavePlayerParty
	def_special LoadPlayerParty
	def_special ChooseHalfPartyForBattle, waitstate=1
	def_special Script_ShowLinkTrainerCard, waitstate=1
	def_special ObjectEventInteractionGetBerryTreeData
	def_special ObjectEventInteractionGetBerryName
	def_special ObjectEventInteractionGetBerryCountString
	def_special Bag_ChooseBerry, waitstate=1
	def_special ObjectEventInteractionPlantBerryTree
	def_special ObjectEventInteractionPickBerryTree
	def_special ObjectEventInteractionRemoveBerryTree
	def_special ObjectEventInteractionWaterBerryTree
	def_special PlayerHasBerries
	def_special IsEnigmaBerryValid
	def_special GetTrainerBattleMode
	def_special ShowTrainerIntroSpeech
	def_special ShowTrainerCantBattleSpeech
	def_special GetTrainerFlag
	def_special DoTrainerApproach, waitstate=1
	def_special PlayTrainerEncounterMusic
	def_special ShouldTryRematchBattle
	def_special IsTrainerReadyForRematch
	def_special BattleSetup_StartRematchBattle, waitstate=1
	def_special ShowPokemonStorageSystemPC, waitstate=1
	def_special HasEnoughMonsForDoubleBattle
	def_special TurnOffTVScreen
	def_special DoTVShow
	def_special DoPokeNews
	def_special GetRandomActiveShowIdx
	def_special GetSelectedTVShow
	def_special InterviewBefore
	def_special InterviewAfter
	def_special IsLeadMonNicknamedOrNotEnglish
	def_special SetContestCategoryStringVarForInterview
	def_special GetNextActiveShowIfMassOutbreak
	def_special IsTVShowAlreadyInQueue
	def_special CheckForPlayersHouseNews
	def_special GetMomOrDadStringForTVMessage
	def_special ResetTVShowState
	def_special GetContestWinnerId
	def_special GetContestPlayerId
	def_special GetNpcContestantLocalId
	def_special BufferContestWinnerTrainerName
	def_special BufferContestWinnerMonName
	def_special BufferContestTrainerAndMonNames
	def_special GetContestMonConditionRanking
	def_special SetContestTrainerGfxIds
	def_special TryEnterContestMon
	def_special GetContestantNamesAtRank
	def_special SetLinkContestPlayerGfx
	def_special GetContestMonCondition
	def_special HasMonWonThisContestBefore
	def_special GiveMonContestRibbon
	def_special IsContestDebugActive
	def_special GiveMonArtistRibbon
	def_special TryContestGModeLinkup, waitstate=1
	def_special SaveGame, waitstate=1
	def_special DoWateringBerryTreeAnim, waitstate=1
	def_special ShowEasyChatScreen
	def_special ShowEasyChatProfile
	def_special Script_GetCurrentMauvilleMan
	def_special HasBardSongBeenChanged
	def_special SaveBardSongLyrics
	def_special HasHipsterTaughtWord
	def_special SetHipsterTaughtWord
	def_special HipsterTryTeachWord
	def_special PlayBardSong
	def_special SetMauvilleOldManObjEventGfx
	def_special GenerateGiddyLine
	def_special GiddyShouldTellAnotherTale
	def_special StorytellerGetFreeStorySlot
	def_special Script_StorytellerDisplayStory
	def_special StorytellerStoryListMenu, waitstate=1
	def_special StorytellerUpdateStat
	def_special Script_StorytellerInitializeRandomStat
	def_special HasStorytellerAlreadyRecorded
	def_special TraderMenuGetDecoration, waitstate=1
	def_special GetTraderTradedFlag
	def_special DoesPlayerHaveNoDecorations
	def_special IsDecorationCategoryFull
	def_special TraderShowDecorationMenu, waitstate=1
	def_special TraderDoDecorationTrade
	def_special GetSeedotSizeRecordInfo
	def_special CompareSeedotSize
	def_special GetLotadSizeRecordInfo
	def_special CompareLotadSize
	def_special TryPutNameRaterShowOnTheAir
	def_special BufferMonNickname
	def_special IsMonOTIDNotPlayers
	def_special BufferTrendyPhraseString
	def_special IsTrendyPhraseBoring
	def_special BufferDeepLinkPhrase
	def_special GetDewfordHallPaintingNameIndex
	def_special SwapRegisteredBike
	def_special CalculatePlayerPartyCount
	def_special CountPartyNonEggMons
	def_special CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	def_special ShouldReadyContestArtist
	def_special SaveMuseumContestPainting
	def_special DoesContestCategoryHaveMuseumPainting
	def_special CountPlayerMuseumPaintings
	def_special ShowContestPainting  @ Unused, redundant with showcontestpainting command
	def_special MauvilleGymSetDefaultBarriers
	def_special MauvilleGymPressSwitch
	def_special ShowFieldMessageStringVar4
	def_special DrawWholeMapView
	def_special StorePlayerCoordsInVars
	def_special MauvilleGymDeactivatePuzzle
	def_special PetalburgGymSlideOpenRoomDoors, waitstate=1
	def_special PetalburgGymUnlockRoomDoors
	def_special GetPlayerTrainerIdOnesDigit
	def_special GetPlayerBigGuyGirlString
	def_special GetRivalSonDaughterString
	def_special SetHiddenItemFlag
	def_special CableCarWarp
	def_special CableCar, waitstate=1
	def_special Overworld_PlaySpecialMapMusic
	def_special StartWallClock, waitstate=1
	def_special Special_ViewWallClock, waitstate=1
	def_special ChooseStarter, waitstate=1
	def_special StartWallyTutorialBattle, waitstate=1
	def_special ChangePokemonNickname, waitstate=1
	def_special ChoosePartyMon, waitstate=1
	def_special GetFirstFreePokeblockSlot
	def_special DoBerryBlending, waitstate=1
	def_special PlayRoulette, waitstate=1
	def_special IsFanClubMemberFanOfPlayer
	def_special GetNumFansOfPlayerInTrainerFanClub
	def_special BufferFanClubTrainerName
	def_special TryLoseFansFromPlayTimeAfterLinkBattle
	def_special TryLoseFansFromPlayTime
	def_special SetPlayerGotFirstFans
	def_special UpdateTrainerFanClubGameClear
	def_special Script_TryGainNewFanFromCounter
	def_special RockSmashWildEncounter
	def_special GabbyAndTyGetBattleNum
	def_special GabbyAndTyAfterInterview
	def_special GabbyAndTyBeforeInterview
	def_special DoTVShowInSearchOfTrainers
	def_special IsGabbyAndTyShowOnTheAir
	def_special GabbyAndTyGetLastQuote
	def_special GabbyAndTyGetLastBattleTrivia
	def_special GetGabbyAndTyLocalIds
	def_special GetBattleOutcome
	def_special GetDaycareMonNicknames
	def_special GetDaycareState
	def_special RejectEggFromDayCare
	def_special GiveEggFromDaycare
	def_special SetDaycareCompatibilityString
	def_special GetSelectedMonNicknameAndSpecies
	def_special StoreSelectedPokemonInDaycare
	def_special ChooseSendDaycareMon, waitstate=1
	def_special ShowDaycareLevelMenu, waitstate=1
	def_special GetNumLevelsGainedFromDaycare
	def_special GetDaycareCostAndPrepareString
	def_special TakePokemonFromDaycare
	def_special ScriptHatchMon
	def_special EggHatch, waitstate=1
	def_special CheckDaycareMonReceivedMail
	def_special ShowLinkBattleRecords
	def_special IsEnoughForCostInVar0x8005
	def_special SubtractMoneyFromVar0x8005
	def_special TryFieldPoisonWhiteOut, waitstate=1
	def_special SetCB2WhiteOut, waitstate=1
	def_special RotatingGate_InitPuzzle
	def_special RotatingGate_InitPuzzleAndGraphics
	def_special SetSSTidalFlag
	def_special ResetSSTidalFlag
	def_special EnterSafariMode
	def_special ExitSafariMode
	def_special GetPokeblockFeederInFront
	def_special OpenPokeblockCaseOnFeeder, waitstate=1
	def_special IsMirageIslandPresent
	def_special UpdateShoalTideFlag
	def_special InitBirchState
	def_special ScriptGetPokedexInfo
	def_special ShowPokedexRatingMessage
	def_special DoPCTurnOnEffect
	def_special DoPCTurnOffEffect
	def_special SetDeptStoreFloor
	def_special DoLotteryCornerComputerEffect
	def_special EndLotteryCornerComputerEffect
	def_special ChooseMonForMoveRelearner, waitstate=1
	def_special MoveDeleterChooseMoveToForget
	def_special MoveDeleterForgetMove
	def_special BufferMoveDeleterNicknameAndMove
	def_special GetNumMovesSelectedMonHas
	def_special TeachMoveRelearnerMove, waitstate=1
	def_special GetRecordedCyclingRoadResults
	def_special Special_BeginCyclingRoadChallenge
	def_special GetPlayerAvatarBike
	def_special FinishCyclingRoadChallenge
	def_special UpdateCyclingRoadState
	def_special GetLeadMonFriendshipScore
	def_special CallFrontierUtilFunc
	def_special CallBattleTowerFunc
	def_special CallBattleDomeFunction
	def_special CallBattlePalaceFunction
	def_special CopyEReaderTrainerGreeting
	def_special DoSpecialTrainerBattle, waitstate=1
	def_special CallBattleArenaFunction
	def_special CallBattleFactoryFunction
	def_special CallBattlePikeFunction
	def_special CallBattlePyramidFunction
	def_special StopMapMusic
	def_special CallVerdanturfTentFunction
	def_special CallFallarborTentFunction
	def_special CallSlateportTentFunction
	def_special ChoosePartyForBattleFrontier, waitstate=1
	def_special ValidateEReaderTrainer
	def_special GetBattleTowerSinglesStreak
	def_special ReducePlayerPartyToSelectedMons
	def_special BedroomPC, waitstate=1
	def_special PlayerPC, waitstate=1
	def_special FieldShowRegionMap, waitstate=1
	def_special GetInGameTradeSpeciesInfo
	def_special CreateInGameTradePokemon
	def_special DoInGameTradeScene, waitstate=1
	def_special GetTradeSpecies
	def_special GetWeekCount
	def_special RetrieveLotteryNumber
	def_special PickLotteryCornerTicket
	def_special ShowBerryBlenderRecordWindow
	def_special ResetTrickHouseNuggetFlag
	def_special SetTrickHouseNuggetFlag
	def_special ScriptMenu_CreatePCMultichoice, waitstate=1
	def_special AccessHallOfFamePC, waitstate=1
	def_special Special_ShowDiploma, waitstate=1
	def_special CheckLeadMonCool
	def_special CheckLeadMonBeauty
	def_special CheckLeadMonCute
	def_special CheckLeadMonSmart
	def_special CheckLeadMonTough
	def_special LookThroughPorthole, waitstate=1
/*	def_special DoSoftReset*/
	def_special GameClear, waitstate=1
	def_special MoveElevator, waitstate=1
	def_special ShowGlassWorkshopMenu
	def_special SpawnCameraObject
	def_special RemoveCameraObject
	def_special GetPokeblockNameByMonNature
	def_special GetSecretBaseNearbyMapName
	def_special CheckRelicanthWailord
	def_special ShouldDoBrailleRegirockEffectOld
	def_special DoOrbEffect
	def_special FadeOutOrbEffect, waitstate=1
	def_special WaitWeather, waitstate=1
	def_special BufferEReaderTrainerName
	def_special GetSlotMachineId
	def_special GetPlayerFacingDirection
	def_special FoundAbandonedShipRoom1Key
	def_special FoundAbandonedShipRoom2Key
	def_special FoundAbandonedShipRoom4Key
	def_special FoundAbandonedShipRoom6Key
	def_special LeadMonHasEffortRibbon
	def_special GiveLeadMonEffortRibbon
	def_special Special_AreLeadMonEVsMaxedOut
	def_special Script_FacePlayer
	def_special Script_ClearHeldMovement
	def_special InitRoamer
	def_special TryUpdateRusturfTunnelState
	def_special IsGrassTypeInParty
	def_special DoContestHallWarp, waitstate=1
	def_special LoadWallyZigzagoon
	def_special IsStarterInParty
	def_special CopyCurSecretBaseOwnerName_StrVar1
	def_special ScriptCheckFreePokemonStorageSpace
	def_special DoSealedChamberShakingEffect_Long, waitstate=1
	def_special ShowDeptStoreElevatorFloorSelect
	def_special InteractWithShieldOrTVDecoration
	def_special IsPokerusInParty
	def_special SetSootopolisGymCrackedIceMetatiles
	def_special ShakeCamera
	def_special StartGroudonKyogreBattle
	def_special BattleSetup_StartLegendaryBattle, waitstate=1
	def_special StartRegiBattle, waitstate=1
	def_special SetTrainerFacingDirection
	def_special DoSealedChamberShakingEffect_Short, waitstate=1
	def_special FoundBlackGlasses
	def_special StartDroughtWeatherBlend
	def_special DoDiveWarp
	def_special DoFallWarp, waitstate=1
	def_special ShowContestEntryMonPic
	def_special HideContestEntryMonPic
	def_special SetEReaderTrainerGfxId
	def_special BattleSetup_StartLatiBattle, waitstate=1
	def_special SetRoute119Weather
	def_special SetRoute123Weather
	def_special GetContestMultiplayerId
	def_special ScriptGetPartyMonSpecies
	def_special IsSelectedMonEgg
	def_special TryInitBattleTowerAwardManObjectEvent
	def_special MoveOutOfSecretBaseFromOutside
	def_special LoadPlayerBag
	def_special Script_FadeOutMapMusic, waitstate=1
	def_special SetPacifidlogTMReceivedDay
	def_special GetDaysUntilPacifidlogTMAvailable
	def_special HasAllHoennMons
	def_special MonOTNameNotPlayer
	def_special BufferLottoTicketNumber
	def_special TryHideBattleTowerReporter
	def_special DoesPartyHaveEnigmaBerry
	def_special GenerateContestRand
	def_special SetChampionSaveWarp
	def_special TryPutTreasureInvestigatorsOnAir
	def_special TryPutLotteryWinnerReportOnAir
	def_special TryPutTrainerFanClubOnAir
	def_special ShouldHideFanClubInterviewer
	def_special ShowGlassWorkshopMenu
	def_special PutFanClubSpecialOnTheAir
	def_special IncrementDailyPlantedBerries
	def_special IncrementDailyPickedBerries
	def_special InitSecretBaseVars
	def_special CheckInteractedWithFriendsSandOrnament
	def_special DeclinedSecretBaseBattle
	def_special DrewSecretBaseBattle
	def_special WonSecretBaseBattle
	def_special LostSecretBaseBattle
	def_special CheckInteractedWithFriendsDollDecor
	def_special CheckInteractedWithFriendsCushionDecor
	def_special CheckInteractedWithFriendsFurnitureBottom
	def_special CheckInteractedWithFriendsFurnitureMiddle
	def_special CheckInteractedWithFriendsFurnitureTop
	def_special CheckInteractedWithFriendsPosterDecor
	def_special SetLilycoveLadyGfx
	def_special Script_GetLilycoveLadyId
	def_special GetFavorLadyState
	def_special BufferFavorLadyRequest
	def_special HasAnotherPlayerGivenFavorLadyItem
	def_special BufferFavorLadyItemName
	def_special BufferFavorLadyPlayerName
	def_special DidFavorLadyLikeItem
	def_special Script_FavorLadyOpenBagMenu, waitstate=1
	def_special Script_DoesFavorLadyLikeItem
	def_special IsFavorLadyThresholdMet
	def_special FavorLadyGetPrize
	def_special SetFavorLadyState_Complete
	def_special GetQuizLadyState
	def_special GetQuizAuthor
	def_special IsQuizLadyWaitingForChallenger
	def_special QuizLadyShowQuizQuestion, waitstate=1
	def_special QuizLadyGetPlayerAnswer, waitstate=1
	def_special IsQuizAnswerCorrect
	def_special BufferQuizPrizeItem
	def_special SetQuizLadyState_Complete
	def_special BufferQuizAuthorNameAndCheckIfLady
	def_special SetQuizLadyState_GivePrize
	def_special ClearQuizLadyPlayerAnswer
	def_special Script_QuizLadyOpenBagMenu, waitstate=1
	def_special ClearQuizLadyQuestionAndAnswer
	def_special QuizLadySetCustomQuestion, waitstate=1
	def_special QuizLadyTakePrizeForCustomQuiz
	def_special GetMysteryGiftCardStat
	def_special QuizLadyRecordCustomQuizData
	def_special QuizLadySetWaitingForChallenger
	def_special BufferQuizCorrectAnswer
	def_special BufferQuizPrizeName
	def_special QuizLadyPickNewQuestion
	def_special ShouldContestLadyShowGoOnAir
	def_special HasPlayerGivenContestLadyPokeblock
	def_special Script_BufferContestLadyCategoryAndMonName
	def_special OpenPokeblockCaseForContestLady, waitstate=1
	def_special SetContestLadyGivenPokeblock
	def_special GetContestLadyMonSpecies
	def_special GetContestLadyCategory
	def_special PutLilycoveContestLadyShowOnTheAir
	def_special CloseBattlePikeCurtain, waitstate=1
	def_special CallApprenticeFunction
	def_special ShouldTryGetTrainerScript
	def_special ShowMapNamePopup
	def_special ShowMapNamePopup
	def_special DoMirageTowerCeilingCrumble, waitstate=1
	def_special SetMirageTowerVisibility
	def_special StartPlayerDescendMirageTower, waitstate=1
	def_special BufferTMHMMoveName
	def_special IsWirelessAdapterConnected
	def_special TryBecomeLinkLeader, waitstate=1
	def_special TryJoinLinkGroup, waitstate=1
	def_special RunUnionRoom
	def_special ShowWirelessCommunicationScreen, waitstate=1
	def_special InitUnionRoom
	def_special BufferUnionRoomPlayerName
	def_special WonderNews_GetRewardInfo
	def_special ChooseMonForWirelessMinigame, waitstate=1
	def_special Script_ResetUnionRoomTrade
	def_special IsBadEggInParty
	def_special ValidateSavedWonderCard
	def_special HasAtLeastOneBerry
	def_special IsPokemonJumpSpeciesInParty
	def_special ShowPokemonJumpRecords, waitstate=1
	def_special IsDodrioInParty
	def_special ShowDodrioBerryPickingRecords, waitstate=1
	def_special OffsetCameraForBattle
	def_special GetDeptStoreDefaultFloorChoice
	def_special BufferVarsForIVRater
	def_special LinkContestWaitForConnection, waitstate=1
	def_special GetWirelessCommType
	def_special LinkContestTryShowWirelessIndicator
	def_special LinkContestTryHideWirelessIndicator
	def_special IsWirelessContest
	def_special ShowRankingHallRecordsWindow
	def_special ScrollRankingHallRecordsWindow
	def_special ShowFrontierManiacMessage
	def_special IsContestWithRSPlayer
	def_special ClearLinkContestFlags
	def_special TryContestEModeLinkup, waitstate=1
	def_special ShowScrollableMultichoice, waitstate=1
	def_special ScrollableMultichoice_TryReturnToList
	def_special BufferBattleTowerElevatorFloors
	def_special TryStoreHeldItemsInPyramidBag
	def_special ChooseItemsToTossFromPyramidBag, waitstate=1
	def_special DoBattlePyramidMonsHaveHeldItem
	def_special BattlePyramidChooseMonHeldItems, waitstate=1
	def_special SetBattleTowerLinkPlayerGfx
	def_special ShowNatureGirlMessage
	def_special ShowBattlePointsWindow
	def_special UpdateBattlePointsWindow
	def_special CloseBattlePointsWindow
	def_special GiveFrontierBattlePoints
	def_special TakeFrontierBattlePoints
	def_special GetFrontierBattlePoints
	def_special ShowFrontierExchangeCornerItemIconWindow
	def_special CloseFrontierExchangeCornerItemIconWindow
	def_special DisplayBerryPowderVendorMenu
	def_special RemoveBerryPowderVendorMenu
	def_special HasEnoughBerryPowder
	def_special TakeBerryPowder
	def_special PrintPlayerBerryPowderAmount
	def_special ShowFrontierGamblerLookingMessage
	def_special ShowFrontierGamblerGoMessage
	def_special Script_DoRayquazaScene, waitstate=1
	def_special OpenPokenavForTutorial, waitstate=1
	def_special ScriptMenu_CreateStartMenuForPokenavTutorial, waitstate=1
	def_special CountPlayerTrainerStars
	def_special BufferBattleFrontierTutorMoveName
	def_special CloseBattleFrontierTutorWindow
	def_special ScrollableMultichoice_RedrawPersistentMenu
	def_special ChooseMonForMoveTutor, waitstate=1
	def_special GetBattleFrontierTutorMoveIndex
	def_special ScrollableMultichoice_ClosePersistentMenu
	def_special DoDeoxysRockInteraction, waitstate=1
	def_special SetDeoxysRockPalette
	def_special CreateEnemyEventMon
	def_special StartMirageTowerDisintegration, waitstate=1
	def_special StartMirageTowerShake, waitstate=1
	def_special StartMirageTowerFossilFallAndSink, waitstate=1
	def_special ChangeBoxPokemonNickname, waitstate=1
	def_special GetPCBoxToSendMon
	def_special ShouldShowBoxWasFullMessage
	def_special SetMatchCallRegisteredFlag
	def_special DoDomeConfetti
	def_special CreateAbnormalWeatherEvent
	def_special GetAbnormalWeatherMapNameAndType
	def_special GetMartEmployeeObjectEventId
	def_special SaveForBattleTowerLink, waitstate=1
	def_special Unused_SetWeatherSunny
	def_special SetUnlockedPokedexFlags
	def_special IsTrainerRegistered
	def_special ShouldDoBrailleRegicePuzzle
	def_special EnableNationalPokedex
	def_special ScriptMenu_CreateLilycoveSSTidalMultichoice, waitstate=1
	def_special GetLilycoveSSTidalSelection
	def_special ScriptMenu_CreateSlateportSSTidalMultichoice, waitstate=1   @ Moemon Kai: SLATEPORT's list, made the same way
	def_special TurnOnTVScreen
	def_special SetMewAboveGrass
	def_special ShouldDistributeEonTicket
	def_special LinkRetireStatusWithBattleTowerPartner, waitstate=1
	def_special BattleTowerReconnectLink
	def_special CallTrainerHillFunction
	def_special Script_DoRayquazaScene, waitstate=1 /* Listed twice*/
	def_special LoopWingFlapSE
	def_special DestroyMewEmergingGrassSprite
	def_special ShowBerryCrushRankings, waitstate=1
	def_special TryBufferWaldaPhrase
	def_special DoWaldaNamingScreen, waitstate=1
	def_special TryGetWallpaperWithWaldaPhrase
	def_special PlayerNotAtTrainerHillEntrance
	def_special GetBattlePyramidHint
	def_special LoadLinkContestPlayerPalettes
	def_special ShowTrainerHillRecords, waitstate=1
	def_special PlayerFaceTrainerAfterBattle
	def_special ResetHealLocationFromDewford
	def_special IsLastMonThatKnowsSurf
	def_special CountPartyAliveNonEggMons
	def_special TryPrepareSecondApproachingTrainer
	def_special RemoveRecordsWindow
	def_special CloseDeptStoreElevatorWindow
	def_special TrySetBattleTowerLinkType
	def_special MP_Coop_JoinCheck
	def_special MP_HeadbuttWildEncounter
	def_special MP_Region_GameCenterOtherFloor
	def_special QzGoldenrodElevatorMenu
	def_special QzGoldenrodElevatorGo
	def_special MP_GatchaTicketForItem
	def_special MP_MoveTutorPrice
	def_special MP_GatchaBuyTicket
	def_special MP_Rematch_Reward
	def_special MP_Rematch_IsEndgame
	def_special MP_Coop_PrepareLearnMove
	def_special MP_Repel_CheckAnother
	def_special MP_Repel_UseAnother
	def_special MP_SecretBase_FixExit
	def_special MP_StartBerryCrush, waitstate=1
	def_special MP_SetPlayerStandInGfx
	def_special MP_World_CutTreeGone
	def_special MP_World_RockGone
	def_special MP_Coop_TryJoinHeldTrainer
	def_special MP_Coop_TakeJoinedOther
	def_special MP_Garden_OpenBoard, waitstate=1
	def_special MP_Garden_ShowDecorationMenu
	def_special MP_Farm_AskPlant
	def_special MP_Farm_AskPick
	def_special Tcg_ClubState
	def_special Tcg_ClubChooseDeck, waitstate=1
	def_special Tcg_ClubTeachingDuel, waitstate=1
	def_special Tcg_ClubCounter, waitstate=1
	def_special Tcg_ClubGiftReady
	def_special Tcg_ClubGiveGift
	def_special Tcg_TalkChallenge, waitstate=1
	def_special Tcg_GameCenterShop, waitstate=1
	def_special Ygo_ClubState
	def_special Ygo_ClubHasCase
	def_special Ygo_ClubChooseDeck, waitstate=1
	def_special Ygo_ClubTeachingDuel, waitstate=1
	def_special Ygo_ClubCounter, waitstate=1
	def_special Ygo_GameCenterShop, waitstate=1
	def_special Tt_SellerState
	def_special Tt_SellerHasCase
	def_special Tt_SellerStarter, waitstate=1
	def_special Tt_SellerShop, waitstate=1
	def_special Tt_MapSetup
	def_special Tt_QueenHere
	def_special Tt_QueenTalk, waitstate=1
	def_special Tt_QueenFirstMeeting
	def_special Mtg_ShopState
	def_special Mtg_ShopStarter, waitstate=1
	def_special Mtg_DuelistState
	def_special Mtg_DuelistChallenge, waitstate=1
	def_special Tcg_FrontierSetup
	def_special S3D_RockClimbSlot
	def_special S3D_RockClimbStart, waitstate=1
	def_special S3D_DefogClear
	def_special MP_Fight_StartCpu, waitstate=1
	def_special MP_Fight_Result
	def_special MP_Fight_SeatCheck
	def_special MP_Fight_Wait, waitstate=1
	def_special MP_Fight_Challenge, waitstate=1
	def_special MP_Rhythm_StepUp
	def_special MP_Rhythm_PlayAlone, waitstate=1
	def_special MP_Rhythm_Wait, waitstate=1
	def_special MP_Rhythm_Join, waitstate=1
	def_special MP_Rhythm_Result
	def_special MP_Sim_Intro
	def_special MP_Sim_CanEnter
	def_special MP_Sim_Next
	def_special MP_Sim_Battle, waitstate=1
	def_special MP_Sim_Won
	def_special MP_Sim_End
	def_special MP_PcMenuChoice
	def_special MP_ShowGlobalPC, waitstate=1
	def_special MP_GlobalPcLinked
	def_special MP_Vm2_StartRead
	def_special MP_Vm2_Busy
	def_special MP_Vm2_Result
	def_special MP_ShowVm2Box, waitstate=1
	def_special MP_Vm2_Returned
	def_special MP_Vm2_Written
	def_special MP_Vm2_Close
	def_special MP_RegionPartyCount
	def_special MP_RegionFirstVisit
	def_special MP_RegionTripAllowed
	def_special MP_RegionFollowNow
	def_special MP_RegionHasLuggage
	def_special MP_Fight_CabinetReady   @ Moemon Fight: the GAME CENTER's arcade cabinets
	def_special Sinnoh_LegendsRefresh   @ Moemon Kai: SINNOH's legendaries on the map (src/sinnoh/s3d_legends.c)
	def_special Sinnoh_ElevatorMenu   @ Moemon Kai: SINNOH's elevators (src/sinnoh/s3d_elevator.c)
	def_special Sinnoh_ElevatorGo
	def_special Sinnoh_LeagueDone   @ Moemon Kai: the REGIS' ruins, the OLD CHATEAU's ROTOM (src/sinnoh/s3d_legends.c)
	def_special Sinnoh_PartyHasRegigigas
	def_special Sinnoh_IsNight
	def_special Sinnoh_RivalVersion   @ Moemon Kai: BARRY's team (src/sinnoh/s3d_legends.c)
	def_special Sinnoh_InGreatMarsh   @ Moemon Kai: the GREAT MARSH's SAFARI GAME ends at its gate (src/sinnoh/s3d_legends.c)
	def_special Sinnoh_SwarmNews   @ Moemon Kai: SINNOH's swarms, HONEY trees (src/sinnoh/s3d_wild.c)
	def_special Sinnoh_HoneyTreeState
	def_special Sinnoh_HoneySlather
	def_special Sinnoh_HoneyTreeMon
	def_special Sinnoh_TrophyGardenToday
	def_special Sinnoh_TrophyGardenAdd
	def_special Sinnoh_FridayMet
	def_special Sinnoh_SpecialRetired   @ (was Sinnoh_SpiritombTower: the HALLOWED TOWER runs Platinum's own script now; kept so the numbers after it stay)
	def_special Sinnoh_SpecialRetired   @ (was Sinnoh_SpiritombPlace: the HALLOWED TOWER runs Platinum's own script now; kept so the numbers after it stay)
	def_special Sinnoh_SpecialRetired   @ (was Sinnoh_SpiritombAfter: the HALLOWED TOWER runs Platinum's own script now; kept so the numbers after it stay)
	def_special Sinnoh_BpMenu
	def_special Sinnoh_BpBuy
	def_special Sinnoh_PastoriaWater
	def_special Sinnoh_SunyshoreTurn
	def_special Sinnoh_CanalaveRide
	def_special Sinnoh_EternaClock
	def_special Sinnoh_VeilstoneBag
	def_special MP_FieldMoveHasBadge
	def_special Sinnoh_HallInfo
	def_special Sinnoh_HallSetMon
	def_special Sinnoh_HallTypeMenu
	def_special Sinnoh_HallBattle
	def_special Sinnoh_HallWon
	def_special Sinnoh_HallEnd
	def_special Sinnoh_FrontierInfo
	def_special Sinnoh_FrontierAddMon
	def_special Sinnoh_CastleMenu
	def_special Sinnoh_CastleBuy
	def_special Sinnoh_ArcadeSpin
	def_special Sinnoh_FrontierBattle
	def_special Sinnoh_FrontierWon
	def_special Sinnoh_FrontierEnd
	def_special Sinnoh_StarterMenu
	.include "data/qz_specials.inc"   @ Moemon Kai: Quetzal's specials (Johto / Kanto)
	def_special MP_BufferItemPocket   @ Moemon Kai: JOHTO / KANTO "put away ... Pocket:" (the BAG's eight pockets)
	def_special Sinnoh_CatchingTutorial, waitstate=1   @ Moemon Kai: Platinum's catching tutorial on ROUTE 202 (battle_setup.c)
	def_special MP_GatchaTicketToast   @ Moemon Kai: a story item's MOEGATCHA TICKET in SINNOH's converted scripts (mp_gatcha.c)
	def_special Sinnoh_TvChooseWord, waitstate=1   @ Moemon Kai: SINNOH's TV reporters' one word (src/sinnoh/s3d_tv.c)
	def_special Sinnoh_UndergroundBulging   @ Moemon Kai: SINNOH's Underground, a dig spot's question (src/sinnoh/s3d_mining.c)
	def_special Sinnoh_UndergroundDig, waitstate=1   @ Moemon Kai: SINNOH's Underground, the digging screen (src/sinnoh/s3d_mining.c)
	def_special Sinnoh_ScratchOffOpen, waitstate=1   @ Moemon Kai: the BATTLE FRONTIER's Scratch-Off Cards (src/sinnoh/s3d_scratch.c)
	def_special Sinnoh_ScratchOffWonItem
	def_special Sinnoh_ExplorerKitUse, waitstate=1   @ Moemon Kai: SINNOH's EXPLORER KIT, down into the Underground or up (src/sinnoh/s3d_underground.c)
	def_special BattleSetup_StartScriptedWildBattle   @ Moemon Kai: SINNOH's converted StartWildBattle (ROUTE 209's SPIRITOMB, the OLD CHATEAU's ROTOM)
	def_special MP_PlayerHasHmVar
	def_special MP_ReturnToTitle   @ Moemon Kai: OPTIONS > RETURN TO MAIN MENU (src/option_menu.c)
	def_special QzNameJohtoRival   @ Moemon Kai: Crystal names JOHTO's rival at ELM's (qz_specials.c)
	def_special QzMomBankState   @ Moemon Kai: Crystal's BANK OF MOM (src/mp/mp_mombank.c)
	def_special QzMomBankSetSaving
	def_special QzMomBankAmount
	def_special QzFruitTreeCheck   @ Moemon Kai: JOHTO's APRICORN trees and KURT's BALLS (src/mp/mp_apricorn.c)
	def_special QzFruitTreePick
	def_special QzKurtBallState
	def_special QzKurtBallTaken
	def_special QzHasApricorn
	def_special QzKurtChooseApricorn
	def_special Maker_ItemBallItem   @ Moemon Maker: an item ball the user put down (src/maker/maker_overrides.c)
	def_special MP_Region_BufferName   @ Moemon Kai: the region's name into STR_VAR_1 (src/mp/mp_region.c)
	def_special MP_Region_GameCenterLooks   @ Moemon Kai: the GAME CENTER's 3F patrons by region (src/mp/mp_region.c)
	def_special MP_Region_BufferGameCorner
	def_special MP_JohtoBerries_NotRipe   @ Moemon Kai: JOHTO's BERRY patches (src/mp/mp_apricorn.c)
	def_special MP_MagnetTrainOpen   @ Moemon Kai: GOLDENROD <-> SAFFRON (src/mp/mp_region.c)
	def_special MP_JohtoRoamer_Init
	def_special MP_HiddenCoinsAmount
	def_special MP_HiddenCoinsFit
	def_special MP_RegionGateCross
	def_special MP_MakeScriptedWildShiny
	def_special QzNameKantoRival   @ Moemon Kai: FireRed names KANTO's rival at OAK's (qz_specials.c)
	def_special MP_JohtoWeekday
	def_special MP_JohtoGsBallReady
	def_special MP_CapeBrinkLeadMove
	def_special MP_CapeBrinkTaught
	def_special MP_DaisyMassage
	def_special GetMagikarpSizeRecordInfo
	def_special CompareMagikarpSize
	def_special GetHeracrossSizeRecordInfo
	def_special CompareHeracrossSize
	def_special MP_LeadFriendship
	def_special MP_PokeSeer
	def_special MP_PokeSeerOT
	def_special MP_PokeSeerLevel
	def_special MP_PokeSeerAdvice
	def_special MP_HaircutBrother
	def_special MP_ReturnShuckie
	def_special GetJohtoMagikarpSizeRecordInfo
	def_special CompareJohtoMagikarpSize
	def_special MP_JohtoCatchingTutorial
	def_special Mtg_DuelistHello
	def_special Mtg_ShopBoosters, waitstate=1
	def_special QzIsNight   @ Moemon Kai: Crystal's checktime NITE (qz_specials.c; docs/REGIONS_AUDIT.md 101)
	def_special QzRuinsWallsCheck   @ Moemon Kai: the RUINS OF ALPH's walls as Crystal's (qz_specials.c; docs/REGIONS_AUDIT.md 138)
	def_special QzRuinsWallsOpen
	def_special QzAllUnownCaught
	def_special QzShowUnownWord, waitstate=1
	def_special MP_TCard_PrintPhoto
	def_special MP_TCard_StickerBragFlags
	def_special MP_TCard_StickerManMet
	def_special MP_TCard_StickerBrag
	def_special MP_Gen_CapNow
	def_special MP_KantoCatchingTutorial
	def_special MP_FanClub_Enter
	def_special MP_FanClub_TryLoseFansFromPlayTime
	def_special MP_FanClub_NumFans
	def_special MP_FanClub_IsFan
	def_special MP_FanClub_BufferTrainerName
	def_special PutMonInRoute5Daycare
	def_special GetCostToWithdrawRoute5DaycareMon
	def_special IsThereMonInRoute5Daycare
	def_special GetNumLevelsGainedForRoute5DaycareMon
	def_special TakePokemonFromRoute5Daycare
	def_special MP_JohtoDaycare_Slot
	def_special MP_JohtoDaycare_CheckPick
	def_special MP_JohtoDaycare_Deposit
	def_special MP_JohtoDaycare_Withdraw
	def_special MP_JohtoDaycare_Flags
	def_special MP_JohtoDaycare_YardMon
	def_special MP_JohtoDaycare_YardOther
	def_special MP_MtSilverOpen
	def_special MP_StartLinkMinigame, waitstate=1
	def_special MP_Minigame_HostJoyful
	def_special HasAllMons   @ Moemon Kai: FireRed's NATIONAL DEX completion (OAK's rating in KANTO, audit case 64)
	def_special QzBugContestSwitch   @ Moemon Kai: Crystal's Bug-Catching Contest (src/qz_bugcontest.c, audit case 97)
	def_special QzBugContestDay
	def_special QzBugContestBufferLead
	def_special QzBugContestCanEnter
	def_special QzBugContestMinutesLeft
	def_special QzBugContestHoldPrize
	def_special QzBugContestHeldPrize
	def_special QzBugContestClearPrize
	def_special QzBugContestSetupPark
	def_special MP_Buena_BufferChoices   @ Moemon Kai: Crystal's BUENA's PASSWORD (src/mp/mp_buena.c, audit case 141)
	def_special MP_Buena_CheckAnswer
	def_special MP_Buena_CardFull
	def_special MP_Buena_ShowPoints
	def_special MP_Buena_HidePoints
	def_special MP_Buena_PrizeMenu, waitstate=1
	def_special MP_Buena_BufferPrize
	def_special MP_Buena_Pay
	def_special MP_Buena_CanAfford
	def_special SafariZone_InKanto   @ Moemon Kai: KANTO's SAFARI ZONE as FireRed's (src/safari_zone.c, audit case 62)
	def_special MP_JohtoMonCheck   @ Moemon Kai: Crystal's legendary story (src/mp/mp_johto_legend.c, audit cases 65 / 139)
	def_special MP_JohtoBeastsCheck
	def_special MP_JohtoLegendAfterBattle
	def_special MP_JohtoLeagueBeaten
	def_special CallKantoTrainerTowerFunc   @ Moemon Kai: KANTO's TRAINER TOWER as FireRed's (src/mp/mp_trainer_tower.c, audit case 10)
	def_special MP_TrainerTower_Leave
	def_special CallJohtoBattleTowerFunc   @ Moemon Kai: JOHTO's BATTLE TOWER as Crystal's (src/mp/mp_johto_tower.c, audit case 37)
	def_special Sinnoh_TvChooseTwoWords, waitstate=1   @ Moemon Kai: JUBILIFE TV's questionnaire, two words (src/sinnoh/s3d_tv.c)
	def_special Sinnoh_ContestLinkWait, waitstate=1   @ Moemon Kai: SUPER CONTESTS with friends, the group (src/sinnoh/s3d_contest_link.c)
	def_special Sinnoh_BrainText
	def_special S3D_Dw_Surf, waitstate=1   @ Moemon Kai: SURF on a DISTORTION WORLD platform (src/sinnoh/s3d_distortion.c)
	def_special MP_BattleIsland_Sail   @ Moemon Kai: the boat to BATTLE ISLAND and back (src/mp/mp_battleisland.c)
	def_special MP_BattleIsland_Return
	def_special MP_Stadium_BufferNews   @ Moemon Kai: POKéMON STADIUM (src/mp/mp_stadium.c, mp_stadium_ui.c)
	def_special MP_Stadium_Open
	def_special Orre_WorldMap, waitstate=1   @ Moemon Kai: ORRE's world map, Colosseum's own screen (src/orre/worldmap.c)
	def_special Orre_WorldMapTravel
	def_special Orre_RelicStone, waitstate=1   @ Moemon Kai: the RELIC STONE purifies a Shadow Pokémon (party_menu.c)
	def_special Orre_Sail   @ Moemon Kai: the boat to ORRE and back (src/orre/orre_ferry.c; the scripts waitstate)
	def_special Orre_SailBack
	def_special Orre_CheckBoat   @ (waitstate in the script: ORRE's packs before the boat sails)
	def_special Orre_DownloadPacks
	def_special Orre_ShadowAboard   @ (VAR_RESULT: a Shadow Pokémon in the party: it can't leave ORRE)
	def_special Mtg_ClubSetUp   @ Moemon Kai: MOSSDEEP's CARD CLUB, its people (src/mtg/mtg_club.c)
	def_special Mtg_ClubSeat
	def_special Mtg_ClubBackDoor
	def_special Mtg_ClubTalk
	def_special Orre_SetFoePerson   @ Moemon Kai: the next battle's foe is an ORRE person (src/orre/orre_people.c)
	def_special Orre_StartBattle   @ Moemon Kai: Colosseum's battle VAR_0x8004 (src/orre/orre_battle.c)
	def_special Orre_BattleResultToVar   @ Moemon Kai: VAR_RESULT = the last ORRE battle's result
	def_special Orre_VmHold   @ Moemon Kai: a Colosseum scene holds the field (src/orre/orre_vm.c)
	def_special Orre_VmHolding   @ Moemon Kai: ... TRUE while it still does
	def_special Orre_VmTalk   @ Moemon Kai: an ORRE person's talk script (src/orre/orre_vm.c)
	def_special Orre_VmScreen   @ Moemon Kai: ORRE: the Kai screen a scene opens (src/orre/orre_vm.c)
	def_special Orre_VmShop
	def_special Orre_VmCheck   @ Moemon Kai: ORRE: a check spot of Colosseum's
	def_special Orre_VmWarp   @ Moemon Kai: ORRE: floorLink's warp, its choices (src/orre/orre_vm.c)
	def_special Orre_VmChoice
	def_special Orre_VmChoiceDone
	def_special Orre_VmStaffRoll   @ Moemon Kai: ORRE: Colosseum's staff roll (src/orre/orre_credits.c)
	def_special Orre_VmEnded
	def_special Orre_VmName   @ Moemon Kai: ORRE: the partner's name (Colosseum's menuNameEntryOpen)
	def_special Orre_VmTouch
	def_special Orre_VmTreasure   @ Moemon Kai: ORRE: a treasure opened (src/orre/orre_seq.inc.c)
	def_special Orre_Mail_Open   @ Moemon Kai: ORRE: the P·DA's e-mail (src/orre/orre_mail.c), waitstate
	def_special Orre_Opening   @ Moemon Kai: ORRE's opening (src/orre/orre_opening.c), waitstate
	def_special Orre_OpeningNeeded
	def_special MP_RegionKeyItemsStay   @ Moemon Kai: customs, a region's own KEY ITEMS stay (src/mp/mp_regionitems.c)
	@ Moemon Kai: the first voyage's ship (src/mp/mp_ship.c)
	def_special MP_ShipGreetDue
	def_special MP_ShipArrange
	def_special MP_ShipGreet
	def_special MP_ShipTalk
	def_special MP_ShipCheckNear
	def_special MP_ShipShowMon
	def_special MP_ShipGiftDone
	def_special MP_ShipAnnounce
	def_special MP_ShipBed
	def_special MP_ShipDock
	def_special MP_ShipExit
	def_special MP_ShipPorthole
	def_special MP_ShipSpyglassAsk
	def_special MP_ShipLeave, waitstate=1
	def_special MP_ShipSpyglass, waitstate=1
	def_special MP_ArrivalGuideSpawn
	def_special MP_ArrivalGuideRemove
	def_special MP_ArrivalText
	def_special MP_ArrivalCanHold
	def_special MP_ArrivalHold
	def_special MP_ArrivalPartnerBack
	def_special MP_ArrivalFaceProf
	def_special MP_ArrivalToTown, waitstate=1
	def_special MP_ArrivalToRoom, waitstate=1
	def_special U3D_VmMapLoad   @ Moemon Kai: UNOVA: Black's zone-change and field-init scripts (src/unova/u3d_vm.c)
	def_special U3D_VmTalk   @ Moemon Kai: UNOVA: the person talked to runs Black's script (waitstate)
	def_special U3D_VmSign   @ Moemon Kai: ... the sign looked at
	def_special U3D_VmPos   @ Moemon Kai: ... the trigger spot stepped on
	def_special U3D_VmHold   @ Moemon Kai: ... a scene holds the field until it ends
	def_special U3D_VmScreen   @ Moemon Kai: UNOVA: the screen Black's script wants (0: it ended)
	def_special U3D_VmOpenScreen   @ Moemon Kai: ... opened (waitstate: back when it closes)
	def_special U3D_VmResume   @ Moemon Kai: ... and Black's script goes on
	def_special U3D_VmRideKind   @ Moemon Kai: UNOVA: ELESA's gym's coaster ride (1: the cart goes, 0x8004 / 0x8005 the dock)
	def_special U3D_VmRideLocked   @ Moemon Kai: ... a lane still locked: Black's scripts there
	def_special U3D_VmCartGate   @ Moemon Kai: UNOVA: ELESA's gym's coasters (Black's ride event)
	def_special U3D_VmCartBoard
	def_special U3D_VmCartRide
	def_special U3D_VmCannon   @ Moemon Kai: UNOVA: SKYLA's gym's cannons (Black's climb in; 0x8004 / 0x8005 the landing)
	def_special U3D_VmCannonAim   @ Moemon Kai: UNOVA: ... the cannon aims
	def_special U3D_VmDoorOpen   @ Moemon Kai: UNOVA: a door walked at opens
	def_special U3D_VmCannonFly   @ Moemon Kai: UNOVA: ... the shot and the flight
	def_special U3D_VmIceSlide   @ Moemon Kai: UNOVA: BRYCEN's gym's ice slides (Black's script hands the player to one)
	def_special MP_ChatterField_Prepare   @ Moemon Kai: CHATTER from the party menu: the CHATOT's picture, a saying to forget (mp_chatter.c)
	def_special MP_ChatterField_Start   @ Moemon Kai: ... the microphone listens (FALSE: none)
	def_special MP_ChatterField_Wait   @ Moemon Kai: ... the second heard becomes the saying (waitstate)
