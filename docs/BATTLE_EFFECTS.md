# Which effect is which overlay

Written by [tools/battle_effects.py](../tools/battle_effects.py); do not edit by hand.

A command record holds a name and two effect numbers (`BattleActionData.name`,
`.magicEffect`). Effect number `n` is container `9044 + n`. `MsGetMagicEffNum`
(`src/game/battle/ms_command.c`) picks the first or the second number:

- commands of aeons: the second one is a short version. It plays after the first
  use, unless a menu option turns it off
- all other commands: the second one is used under water
- four overdrive kinds have their own effects per language (`FFXGetLang` values)

Of 584 containers, 471 are used by a command. For 82 others the text
in italics describes what the effect looks like. It comes from
[noclip.website](https://github.com/magcius/noclip.website) (MIT licence) and is
not game data. 31 have no description. A script can also start an effect by
its number, so an empty row does not mean that the effect is unused.

The numbers after a name are command IDs. The English texts of the PAL disc are
used. Commands without a name are left out.

| Container | Effect | Used by |
|---|---|---|
| 09044 | 000 |  |
| 09047 | 003 | Cheer `301A` |
| 09048 | 004 | Focus `301C` |
| 09049 | 005 | Reflex `301D` |
| 09050 | 006 | Aim `301B` |
| 09051 | 007 | Luck `301E` |
| 09052 | 008 | Jinx `301F` |
| 09053 | 009 | Lancet `3020`, Soul Spring `203E` |
| 09054 | 00A | Haste `3036`, Hastega `3037`, Chocobo Feather `2036`, Chocobo Wing `2037` |
| 09058 | 00E | Slow `3038`, Slowga `3039 40ED 608D`, Silver Hourglass `202E`, Gold Hourglass `202F` |
| 09062 | 012 | Spare Change `3024` |
| 09063 | 013 | Spare Change (underwater) `3024` |
| 09064 | 014 | Scan `3032` |
| 09065 | 015 | Power Break `3010` |
| 09066 | 016 | Sleep Attack `3008` |
| 09067 | 017 | Sleep Attack (underwater) `3008` |
| 09068 | 018 | Silence Attack `3009` |
| 09069 | 019 | Silence Attack (underwater) `3009` |
| 09070 | 01A | Dark Attack `300A` |
| 09071 | 01B | Dark Attack (underwater) `300A` |
| 09072 | 01C | Triple Foul `300F` |
| 09073 | 01D | Triple Foul (underwater) `300F` |
| 09074 | 01E | Zombie Attack `300B` |
| 09075 | 01F | Zombie Attack (underwater) `300B` |
| 09076 | 020 | Mana Distiller `2011` |
| 09078 | 022 | Sleep Buster `300C`, Command 93 `6053` |
| 09079 | 023 | Sleep Buster (underwater) `300C` |
| 09080 | 024 | Silence Buster `300D` |
| 09081 | 025 | Silence Buster (underwater) `300D` |
| 09082 | 026 | Dark Buster `300E` |
| 09083 | 027 | Dark Buster (underwater) `300E` |
| 09084 | 028 | Power Distiller `2010` |
| 09086 | 02A | *Anima Summon?, Multiple Headers* |
| 09088 | 02C |  |
| 09089 | 02D | *Water Ripples?* |
| 09090 | 02E | Speed Distiller `2012` |
| 09092 | 030 | *Move Distiller (Unused)* |
| 09094 | 032 | Ability Distiller `2013` |
| 09096 | 034 | Threaten `3025` |
| 09097 | 035 | Provoke `3026` |
| 09098 | 036 | Entrust `3027` |
| 09099 | 037 | Bribe `302A` |
| 09108 | 040 | Threaten (underwater) `3025` |
| 09109 | 041 | Provoke (underwater) `3026` |
| 09111 | 043 | Bribe (underwater) `302A` |
| 09113 | 045 | Sonic Boom `4016`, Paean of the Heavens `40B2` |
| 09114 | 046 | *Ixion Summon* |
| 09115 | 047 | Aerospark `30D3 4064 4110 4116 ...` |
| 09116 | 048 | Breath `4025` |
| 09117 | 049 | Delay Buster `3007` |
| 09118 | 04A | Blizzard `3041 603A` |
| 09120 | 04C | Fire `3042` |
| 09121 | 04D | Fire (underwater) `3042` |
| 09122 | 04E | Thunder `3043` |
| 09123 | 04F | Thunder (underwater) `3043` |
| 09124 | 050 | Water `3044` |
| 09125 | 051 | Water (underwater) `3044` |
| 09126 | 052 | Fira `3045`, Bomb Fragment `201A`, Multi-Fira `60AB`, Command 182 `60AC` |
| 09127 | 053 | Fira (underwater) `3045`, Bomb Fragment (underwater) `201A` |
| 09128 | 054 | Blizzara `3046`, Antarctic Wind `2017`, Multi-Blizzara `60AD`, Command 184 `60AE` |
| 09129 | 055 | Blizzara (underwater) `3046`, Antarctic Wind (underwater) `2017` |
| 09130 | 056 | Thundara `3047`, Electro Marble `201D`, Multi-Thundara `60AF`, Command 186 `60B0` |
| 09131 | 057 | Thundara (underwater) `3047`, Electro Marble (underwater) `201D` |
| 09132 | 058 | Watera `3048`, Fish Scale `2020`, Multi-Watera `60B1`, Command 188 `60B2` |
| 09133 | 059 | Watera (underwater) `3048`, Fish Scale (underwater) `2020` |
| 09134 | 05A | Firaga `3049`, Bomb Core `201B` |
| 09135 | 05B | Firaga (underwater) `3049`, Bomb Core (underwater) `201B` |
| 09136 | 05C | Blizzaga `304A`, Arctic Wind `2018` |
| 09137 | 05D | Blizzaga (underwater) `304A`, Arctic Wind (underwater) `2018` |
| 09138 | 05E | Thundaga `304B`, Lightning Marble `201E`, Thundaja `4113` |
| 09139 | 05F | Thundaga (underwater) `304B`, Lightning Marble (underwater) `201E`, Thundaja (underwater) `4113` |
| 09140 | 060 | Waterga `304C`, Dragon Scale `2021` |
| 09141 | 061 | Waterga (underwater) `304C`, Dragon Scale (underwater) `2021` |
| 09142 | 062 | Death `304F 404B`, Farplane Shadow `2032` |
| 09144 | 064 | Bio `304D`, Poison Fang `202D`, Biora `6077` |
| 09145 | 065 | Bio (underwater) `304D`, Poison Fang (underwater) `202D`, Biora (underwater) `6077` |
| 09146 | 066 | Demi `304E`, Nega Burst `30A9`, Black Hole `30AA`, Shadow Gem `2029`, Mega-Graviton `4105 4129` |
| 09147 | 067 | Demi (underwater) `304E`, Nega Burst (underwater) `30A9`, Black Hole (underwater) `30AA`, Shadow Gem (underwater) `2029`, Mega-Graviton (underwater) `4105 4129` |
| 09148 | 068 | Flare `3052 6079`, Shining Gem `202A` |
| 09149 | 069 | Flare (underwater) `3052 6079`, Shining Gem (underwater) `202A` |
| 09150 | 06A | Ultima `3053 40F3 60F0`, Supreme Gem `202C` |
| 09152 | 06C | Pray `3019`, Cure `302B`, Potion `2000` |
| 09154 | 06E | Cura `302C`, Hi-Potion `2001 603E`, Auto-Potion `4010` |
| 09156 | 070 | Curaga `302D`, Ultra Potion `30AC`, X-Potion `2002`, Mega-Potion `2003`, Al Bhed Potion `2014`, Healing Water `2015` |
| 09158 | 072 | Life `3034`, Auto-Life `311F`, Phoenix Down `2006` |
| 09159 | 073 | Life (underwater) `3034`, Phoenix Down (underwater) `2006` |
| 09160 | 074 | Full-Life `3035 60F5`, Mega Phoenix `30AF 2007`, Final Phoenix `30B0` |
| 09161 | 075 | Full-Life (underwater) `3035 60F5`, Mega Phoenix (underwater) `30AF 2007`, Final Phoenix (underwater) `30B0` |
| 09162 | 076 | Delay Buster (underwater) `3007` |
| 09163 | 077 | Summon `408A` |
| 09164 | 078 | Esuna `3033`, Remedy `200F 6040` |
| 09165 | 079 | Esuna (underwater) `3033`, Remedy (underwater) `200F 6040` |
| 09166 | 07A | Regen `303E`, Healing Spring `203B` |
| 09167 | 07B | Regen (underwater) `303E`, Healing Spring (underwater) `203B` |
| 09168 | 07C | Dispel `303D`, Purifying Salt `203F`, Mimic2 `40A3` |
| 09169 | 07D | Dispel (underwater) `303D`, Purifying Salt (underwater) `203F`, Mimic3 `40A4` |
| 09170 | 07E | Shell `303A`, Lunar Curtain `2038`, Mimic4 `40A5` |
| 09171 | 07F | Shell (underwater) `303A`, Lunar Curtain (underwater) `2038` |
| 09172 | 080 | Protect `303B`, Light Curtain `2039` |
| 09174 | 082 | Reflect `303C 605F`, Star Curtain `203A` |
| 09175 | 083 | Reflect (underwater) `303C`, Star Curtain (underwater) `203A` |
| 09176 | 084 | Drain `3050`, Stamina Spring `203D`, Absorb `606D`, Mortibsorption `60A9` |
| 09177 | 085 | Drain (underwater) `3050`, Stamina Spring (underwater) `203D` |
| 09178 | 086 | Osmose `3051 607A`, Mana Spring `203C` |
| 09179 | 087 | Osmose (underwater) `3051 607A`, Mana Spring (underwater) `203C` |
| 09180 | 088 | NulFrost `302E` |
| 09181 | 089 | NulFrost (underwater) `302E` |
| 09182 | 08A | NulBlaze `302F` |
| 09183 | 08B | NulBlaze (underwater) `302F` |
| 09184 | 08C | NulShock `3030` |
| 09185 | 08D | NulShock (underwater) `3030` |
| 09186 | 08E | NulTide `3031` |
| 09187 | 08F | NulTide (underwater) `3031` |
| 09188 | 090 | Auto-Life `3040` |
| 09190 | 092 | Holy `303F`, Blessed Gem `202B` |
| 09192 | 094 | *Valefor Summon?   Texture Issues* |
| 09193 | 095 | Sonic Wings `30CC 405D 60D3` |
| 09194 | 096 | Energy Ray `30CE 403D 60D5` |
| 09195 | 097 | Energy Blast `30CD 40A6 4128 60D4` |
| 09196 | 098 | *Anima Summon?* |
| 09197 | 099 | Pain `30DC 40AF 411D 6052 ...` |
| 09198 | 09A | Oblivion `30DD 40B0 411E 60DF` |
| 09199 | 09B | Thor's Hammer `30D4 4065 4111 60D9` |
| 09201 | 09D | Delay Attack `3006` |
| 09202 | 09E | Delay Attack (underwater) `3006` |
| 09203 | 09F |  |
| 09204 | 0A0 | Die `4075` |
| 09205 | 0A1 | Die `4074` |
| 09206 | 0A2 | *Shiva Summon* |
| 09207 | 0A3 | Heavenly Strike `30D6 4095 40AC 4117 ...` |
| 09208 | 0A4 | Thor's Hammer `40E7 4112` |
| 09209 | 0A5 | Diamond Dust `30D7 4096 4118 60DB` |
| 09210 | 0A6 |  |
| 09211 | 0A7 | Die `4076` |
| 09212 | 0A8 |  |
| 09213 | 0A9 | Impulse `30D9 40AD 411B 60DC` |
| 09214 | 0AA | Mega Flare `30DA 405F 411A 60DD` |
| 09215 | 0AB | Breath `401B` |
| 09216 | 0AC | Breath `401C 40E0` |
| 09217 | 0AD | Breath `401D 40E1` |
| 09218 | 0AE | Breath `401E`, Nothing `40CA` |
| 09219 | 0AF | White Wind `60A1` |
| 09220 | 0B0 | Gaze `400A 4099`, Black Stare `40C3` |
| 09221 | 0B1 | Ultrasonics `400B`, Shockwave `40C4` |
| 09222 | 0B2 | Seed Cannon `4003` |
| 09223 | 0B3 | Seed Burst `4004` |
| 09224 | 0B4 | Water Spurt `4015` |
| 09226 | 0B6 | Sonic Boom `400C 601E` |
| 09227 | 0B7 | Swallow `4005` |
| 09228 | 0B8 | Regurgitate `4006 40EB` |
| 09229 | 0B9 | Earthquake `4008 4093` |
| 09230 | 0BA | Blast Punch `4034` |
| 09231 | 0BB | Rifle `4011 4012` |
| 09232 | 0BC | Doom `306F 404C` |
| 09233 | 0BD | Sonic Wave `4021` |
| 09234 | 0BE | Maelstrom `402F` |
| 09235 | 0BF | Flame Ball `4046 4047`, Salvo `40D0` |
| 09237 | 0C1 | Bad Breath `4053`, Putrid Breath `40B4` |
| 09238 | 0C2 | Gastric Juice `4054`, Mega Gastric Juice `40B5` |
| 09239 | 0C3 | Full-Auto `4057`, Gastric Juice Blast `40B7` |
| 09240 | 0C4 | Berserk (underwater) `400F` |
| 09241 | 0C5 |  |
| 09242 | 0C6 | Self-Destruct `4009` |
| 09243 | 0C7 | GNAW `4052 40A8` |
| 09244 | 0C8 | Blades `4050`, Blade Shower `40BE` |
| 09245 | 0C9 | Heave `4066`, Pop Fly `40EF` |
| 09246 | 0CA | Tail `406A` |
| 09247 | 0CB | Meteor `4069` |
| 09249 | 0CD |  |
| 09250 | 0CE |  |
| 09251 | 0CF | Electrocute `4029` |
| 09252 | 0D0 |  |
| 09261 | 0D9 | Ether `2004` |
| 09263 | 0DB | Turbo Ether `2005` |
| 09265 | 0DD | Elixir `30B1 2008`, Megalixir `30B2 2009`, Super Elixir `30B3`, Final Elixir `30B4` |
| 09273 | 0E5 | Antidote `200A` |
| 09275 | 0E7 | Soft `200B` |
| 09277 | 0E9 | Eye Drops `200C` |
| 09279 | 0EB | Echo Screen `200D`, Magic re-enabled. `6068` |
| 09280 | 0EC | Echo Screen (underwater) `200D` |
| 09281 | 0ED | Holy Water `200E` |
| 09282 | 0EE | Holy Water (underwater) `200E` |
| 09285 | 0F1 | Grenade `308B 2023`, Frag Grenade `308C 2024`, Pineapple `308D`, Potato Masher `308E`, Cluster Bomb `308F`, Tallboy `3090`, and 4 more |
| 09286 | 0F2 | Grenade (underwater) `308B 2023`, Frag Grenade (underwater) `308C 2024`, Pineapple (underwater) `308D`, Potato Masher (underwater) `308E`, Cluster Bomb (underwater) `308F`, Tallboy (underwater) `3090`, and 4 more |
| 09287 | 0F3 | Bash `601F`, Nautilus Charge `605A` |
| 09288 | 0F4 | Appear `6003` |
| 09289 | 0F5 | Toxic Cloud `40F7`, Sigh `6004 6096` |
| 09290 | 0F6 | Toxic Spray `40F8`, Venom `6005 6097` |
| 09291 | 0F7 | Hundred Thorns `40F9`, Staccato `6006` |
| 09292 | 0F8 | Transform `6007` |
| 09293 | 0F9 | Death `6008` |
| 09294 | 0FA | Thwack `6010` |
| 09295 | 0FB | Thwack `6011` |
| 09296 | 0FC | Death `601C` |
| 09297 | 0FD | Death `601D` |
| 09299 | 0FF | *[Death]* |
| 09300 | 100 | Mimic1 `40A2` |
| 09301 | 101 | Death `6030` |
| 09303 | 103 | Out of breath range. `6065` |
| 09304 | 104 | Spines `600A` |
| 09305 | 105 | Poison Breath `6061` |
| 09306 | 106 | Swallow `602E` |
| 09307 | 107 | Regurgitate `602F 6069 606A` |
| 09308 | 108 | Photon Spray `6063` |
| 09309 | 109 | Eraser `40F6`, Stone Gaze `6062` |
| 09310 | 10A | Blender `600B` |
| 09311 | 10B | Death `6014` |
| 09313 | 10D | Gatling Gun `6022` |
| 09314 | 10E | Mana Beam `6021` |
| 09315 | 10F | Karma `4060 40FF` |
| 09316 | 110 | Leaping Swing `4028`, Shinryudan `40D5` |
| 09317 | 111 | Double Reaper `4058` |
| 09318 | 112 | Stone Gaze `4038 40A9`, Cold Stare `40BB` |
| 09319 | 113 | Voodoo `4061 40EA` |
| 09320 | 114 | Sonic Tail `4039`, Space-Time Vorpal `40E2` |
| 09321 | 115 | Breath `406B` |
| 09322 | 116 | Earthquake `4068` |
| 09323 | 117 | Die `4073` |
| 09324 | 118 | Emblem of Fate `403A`, Emblem of the Cosmos `40F1` |
| 09325 | 119 | Core Energy `4022`, Ethereal Cannon `40D8` |
| 09326 | 11A | Shimmering Rain `4023`, Ultra Spark `40D9` |
| 09327 | 11B | Nova `4067`, Armageddon `40F4` |
| 09328 | 11C | Blitzball Rush `600C` |
| 09329 | 11D | Doze Ball `600D` |
| 09330 | 11E | Blind Ball `600E` |
| 09331 | 11F | Mute Ball `600F` |
| 09332 | 120 | Crane `6012` |
| 09333 | 121 | Aqua Shooter `6024` |
| 09334 | 122 | Depth Charges `6025` |
| 09335 | 123 |  |
| 09336 | 124 | *Cage* |
| 09337 | 125 | *Landing* |
| 09338 | 126 | Death `602D` |
| 09339 | 127 | Contamination `40FE`, Venom `6031` |
| 09340 | 128 | Stone Gaze `604C` |
| 09341 | 129 | *[Death]?* |
| 09342 | 12A | Earthquake `402A 406F 604A` |
| 09343 | 12B | Ochu Dance `402B` |
| 09344 | 12C | Single `401F` |
| 09345 | 12D | All `4020` |
| 09346 | 12E | Die `4079` |
| 09347 | 12F | *[Death]?* |
| 09348 | 130 | *Summon* |
| 09349 | 131 | Meteor Strike `30D0 4089 410E 60D6` |
| 09350 | 132 | *Energy Blast* |
| 09351 | 133 | Hellfire `30D1 405E 410C 60D7` |
| 09352 | 134 |  |
| 09353 | 135 |  |
| 09354 | 136 | Seymour dismisses Anima! `6051` |
| 09355 | 137 | Self-Destruct `4042 4048 4049 404A` |
| 09356 | 138 | Thrust Kick `4014` |
| 09357 | 139 | Flamethrower `4013` |
| 09358 | 13A | Convergence `40FB`, Mana Breath `6043` |
| 09359 | 13B | Shining `40BF`, Photon Spray `604B` |
| 09360 | 13C | *Something Dying* |
| 09361 | 13D | Cross Cleave `6074` |
| 09362 | 13E | Death `6013` |
| 09363 | 13F | Magic Break `3011` |
| 09364 | 140 | Armor Break `3012` |
| 09365 | 141 | Mental Break `3013` |
| 09367 | 143 | *Small Smoke Puff* |
| 09368 | 144 | Die `4077` |
| 09369 | 145 | Death `602C` |
| 09370 | 146 | Power Break (underwater) `3010` |
| 09371 | 147 | Magic Break (underwater) `3011` |
| 09372 | 148 | Armor Break (underwater) `3012` |
| 09373 | 149 | Mental Break (underwater) `3013` |
| 09374 | 14A | Fire `6039` |
| 09376 | 14C | Thunder `603B` |
| 09377 | 14D | Water `603C` |
| 09378 | 14E | Berserk `400F` |
| 09379 | 14F | Lord Ochu falls asleep. `6035`, Sleep `6071` |
| 09380 | 150 | Blind `6070` |
| 09381 | 151 | Chaos `40B8`, Shremedy `6041`, Confuse `6072` |
| 09382 | 152 | Pharaoh's Curse `4044`, Calamity `4104`, Curse `607B` |
| 09383 | 153 | Silence `404F 606E` |
| 09384 | 154 | *[Death]* |
| 09385 | 155 | *Gagazet Prominence Seymour Effect* |
| 09386 | 156 | Elemental Shift `6036` |
| 09387 | 157 | Death `6067` |
| 09388 | 158 | Death `60B4` |
| 09389 | 159 | Photon Spray `606B` |
| 09390 | 15A | Attack `6048 6049` |
| 09391 | 15B | Drain Fury `3087` |
| 09392 | 15C | Metamorphosis `607E` |
| 09393 | 15D | Hellbiter `6080` |
| 09394 | 15E | Metamorphosis `607F` |
| 09395 | 15F | Mega Death `6082` |
| 09396 | 160 | Mind Blast `6081 60F6` |
| 09397 | 161 |  |
| 09398 | 162 | Bulldoze `60A5` |
| 09399 | 163 | Guided Missiles `6073` |
| 09400 | 164 | 1000 Needles `4031`, 10000 Needles `40BC` |
| 09401 | 165 | 10000 Needles `4032`, 99999 Needles `40F2` |
| 09402 | 166 | Poison Mist `4051` |
| 09403 | 167 | Body Splash `406C` |
| 09404 | 168 | Mortar `406D` |
| 09405 | 169 | Munch `4056`, Chow Time `40B6` |
| 09406 | 16A | Lord Ochu falls asleep. (underwater) `6035`, Sleep (underwater) `6071` |
| 09407 | 16B | Blind (underwater) `6070` |
| 09408 | 16C | Chaos (underwater) `40B8`, Shremedy (underwater) `6041`, Confuse (underwater) `6072` |
| 09409 | 16D | Pharaoh's Curse (underwater) `4044`, Calamity (underwater) `4104`, Curse (underwater) `607B` |
| 09410 | 16E | Silence (underwater) `404F 606E` |
| 09411 | 16F | *Event Klikk Appearance Effects* |
| 09412 | 170 | *Event Extractor Fight Intro Bubble Stream* |
| 09413 | 171 |  |
| 09414 | 172 | *Event Sahagin Being Eaten* |
| 09415 | 173 | *Event Sahagin Dive Splashes* |
| 09416 | 174 | *Event Besaid Splash* |
| 09418 | 176 | *Event Geosgano Platform Collapse* |
| 09419 | 177 | *Geosgano Escape Corridor Entrance* |
| 09420 | 178 | *Geosgano* |
| 09421 | 179 | Pollen `402C 402D 402E`, Goodnight `40D6` |
| 09422 | 17A | Break `604F` |
| 09423 | 17B | Banish `6050` |
| 09424 | 17C | Desperado `605E` |
| 09425 | 17D | *[Death Anim]* |
| 09426 | 17E | Megiddo Flame `404E` |
| 09427 | 17F | *Lake Macalania Ice Cracking* |
| 09428 | 180 | Aqua Breath `404D` |
| 09429 | 181 | Rainbow `40FA`, Photon Wings `6042` |
| 09430 | 182 | Requiem `30E3` |
| 09431 | 183 | Total Annihilation `6075` |
| 09432 | 184 |  |
| 09433 | 185 | *Macalania Spring, Spherimorph Spawn* |
| 09434 | 186 | Spiral Cut `3060` |
| 09435 | 187 | Slice & Dice `3061` |
| 09436 | 188 | Energy Rain `3062` |
| 09437 | 189 | Blitz Ace `3063` |
| 09438 | 18A | Shooting Star `3064` |
| 09439 | 18B | Dragon Fang `3065` |
| 09440 | 18C | Banishing Blade `3066` |
| 09441 | 18D | Tornado `3067` |
| 09442 | 18E |  |
| 09443 | 18F | Panacea `30AD`, Ultra Cure `30AE` |
| 09444 | 190 | Hot Spurs `30C9` |
| 09445 | 191 | Eccentrick `30CA` |
| 09446 | 192 | NulAll `30B5 312D`, Mega NulAll `30B6`, Hyper NulAll `30B7`, Ultra NulAll `30B8`, Tetra Elemental `2016` |
| 09448 | 194 | Freedom `30C3`, Freedom X `30C4`, Twin Stars `2042`, Three Stars `2045` |
| 09449 | 195 | Quartet of 9 `30C5`, Trio of 9999 `30C6` |
| 09455 | 19B | Fira Fury `307C` |
| 09456 | 19C | Thundara Fury `307E` |
| 09457 | 19D | Blizzara Fury `307D` |
| 09458 | 19E | Watera Fury `307F` |
| 09459 | 19F | Fire Breath `3069` |
| 09460 | 1A0 | Bad Breath `3071` |
| 09461 | 1A1 | Stone Breath `306D` |
| 09462 | 1A2 | White Wind `3070 405A` |
| 09463 | 1A3 | Self-Destruct `306B` |
| 09464 | 1A4 | Seed Cannon `306A` |
| 09465 | 1A5 | Aqua Breath `306E` |
| 09466 | 1A6 | Nova `3073` |
| 09468 | 1A8 | Sunburst `30AB`, Dark Matter `2035` |
| 09469 | 1A9 | Firaga Fury `3080` |
| 09470 | 1AA | Vitality `30BD`, Mega Vitality `30BE`, Hyper Vitality `30BF`, Stamina Tablet `2040`, Stamina Tonic `2043` |
| 09471 | 1AB | Mana `30C0`, Mega Mana `30C1`, Hyper Mana `30C2`, Mana Tablet `2041`, Mana Tonic `2044` |
| 09472 | 1AC | Hero Drink `30C7`, Miracle Drink `30C8` |
| 09473 | 1AD | Death `3120` |
| 09474 | 1AE | *Yojimbo Summon?* |
| 09475 | 1AF | Kozuka `30DF 4082 4107 60E0` |
| 09476 | 1B0 | Wakizashi `30E0 30E1 4083 4108 ...` |
| 09478 | 1B2 | Zanmato `30E2 4085 410A 60E2` |
| 09479 | 1B3 |  |
| 09480 | 1B4 | Die `4078` |
| 09481 | 1B5 | Die `407D` |
| 09482 | 1B6 | Die `407E` |
| 09483 | 1B7 | Thundaga Fury `3082` |
| 09484 | 1B8 | Blizzaga Fury `3081` |
| 09485 | 1B9 | Waterga Fury `3083` |
| 09486 | 1BA | Demi Fury `3085` |
| 09487 | 1BB | Death Fury `3086` |
| 09488 | 1BC | Flare Fury `3089` |
| 09489 | 1BD | Ultima Fury `308A` |
| 09490 | 1BE | Power Shot `30FE` |
| 09491 | 1BF | Spiral Cut (underwater) `3060` |
| 09492 | 1C0 | Slice & Dice (underwater) `3061` |
| 09493 | 1C1 | Energy Rain (underwater) `3062` |
| 09494 | 1C2 | Blitz Ace (underwater) `3063` |
| 09503 | 1CB | Panacea (underwater) `30AD`, Ultra Cure (underwater) `30AE` |
| 09513 | 1D5 | Gravija `6090 60A6` |
| 09514 | 1D6 | Negation `6091 60A7` |
| 09516 | 1D8 | Enters shell. `609A` |
| 09517 | 1D9 | Giga-Graviton `609C` |
| 09518 | 1DA | Gaze `609D 609E 609F 60A0` |
| 09519 | 1DB | Gravija `6083 6094` |
| 09520 | 1DC | *Event Fighting Sin [Death]* |
| 09521 | 1DD | *Event Besaid Splashes?* |
| 09522 | 1DE | Jecht Bomber `6087 60C8` |
| 09523 | 1DF | *Event Baaj Door Explosion* |
| 09524 | 1E0 | *Event Baaj Spark* |
| 09525 | 1E1 | *event salvage deck sin attack* |
| 09526 | 1E2 | Jecht Beam `6084 608A` |
| 09527 | 1E3 | *event oblitzerator appearance dust?* |
| 09528 | 1E4 | *Event Salvage Ship (Bright Light?)* |
| 09529 | 1E5 | Tentacles absorb magic! `6009` |
| 09530 | 1E6 | *Event Oasis Splash* |
| 09531 | 1E7 | *Event Besaid Swimming Trail?* |
| 09532 | 1E8 | *Event Luca Water Lines* |
| 09533 | 1E9 | *Event Ss Liki Battle Start* |
| 09534 | 1EA | *Event Ss Liki Splash* |
| 09535 | 1EB | Osmose Fury `3088` |
| 09536 | 1EC | Bio Fury `3084` |
| 09537 | 1ED | Fire Fury `3079` |
| 09538 | 1EE | Blizzard Fury `3078` |
| 09539 | 1EF | Thunder Fury `307A` |
| 09540 | 1F0 | *Event Kilika Port Smoke* |
| 09541 | 1F1 | *Event Bevelle Tower Of Light Yuna Transform* |
| 09542 | 1F2 | *Event Bevelle Fayth Light* |
| 09543 | 1F3 | *event Luca dock 2 machina activate* |
| 09544 | 1F4 | Water Fury `307B` |
| 09549 | 1F9 | *Event Blitzball blitzoff spinning* |
| 09551 | 1FB |  |
| 09552 | 1FC | Jump `3068` |
| 09554 | 1FE | Thrust Kick `306C` |
| 09555 | 1FF | *Magus Sister Summoning (Textures Need Separate Loading)* |
| 09556 | 200 | Razzia `30E7 40DA 4100 60E4` |
| 09557 | 201 | Camisade `30E5 40DB 4101 60E3` |
| 09558 | 202 | Passado `30E9 40DC 4102 60E5` |
| 09559 | 203 | Delta Attack `30EA 40DD 4106 60E6` |
| 09560 | 204 | Die `407B 40E5` |
| 09563 | 207 |  |
| 09565 | 209 | Bingo! `4088` |
| 09566 | 20A | Wrong! `4087`, Self-Destruct `40E9` |
| 09567 | 20B | *Event Home Outside* |
| 09569 | 20D | Megaton `60BE` |
| 09570 | 20E | Slime `60BF` |
| 09571 | 20F | *Event Maca Woods Central Celestial Sphere Interaction?* |
| 09572 | 210 | Broken shell. `60C0` |
| 09573 | 211 | Death `60C3` |
| 09574 | 212 | Blaster `4070` |
| 09575 | 213 | Blaster `4071`, Hyper Blaster `40B9` |
| 09577 | 215 | Summon `4091`, Summon Anima `60B5` |
| 09578 | 216 | Fire Breath `60A2` |
| 09579 | 217 | Aqua Breath `60A3` |
| 09580 | 218 | *Event Home Env Controls Pyreflies* |
| 09581 | 219 | *Al Bhed Home Pyreflies?* |
| 09583 | 21B | *Event Via Purifico Evrae Pyrefly Stream* |
| 09584 | 21C | *Event Stbv0100 Huge Pyrefly Swarm* |
| 09587 | 21F | Fire Shot `30EF 30F0` |
| 09588 | 220 | Ice Shot `30F1 30F2` |
| 09589 | 221 | Water Shot `30F3 30F4` |
| 09590 | 222 | Thunder Shot `30F5 30F6` |
| 09595 | 227 | Gravija `60B6 60B8` |
| 09597 | 229 | *Event Zanarkand Boss Appearance* |
| 09598 | 22A | Negation `60B7 60B9` |
| 09599 | 22B | Attack Reels `312E` |
| 09600 | 22C | Havoc Shot `30F7 30F8` |
| 09601 | 22D | Time Shot `30F9 30FA` |
| 09602 | 22E | Break Shot `30FB 30FC` |
| 09603 | 22F | Aurochs Shot `30FD` |
| 09605 | 231 | *Event Lchb0800 Sparkle* |
| 09606 | 232 | Death `602A` |
| 09607 | 233 | Hellfire `40E6 410D` |
| 09608 | 234 |  |
| 09609 | 235 | Element Reels `3074`, Attack Reels `3075`, Status Reels `3076`, Aurochs Reels `3077` |
| 09612 | 238 | Summon `408C` |
| 09613 | 239 | Summon `408B` |
| 09614 | 23A | Summon `408E` |
| 09615 | 23B | Mighty Guard `405B 60A4` |
| 09616 | 23C | Mighty Guard `3072 40DE 412A`, Mighty Wall `30B9`, Mighty G `30BA`, Super Mighty G `30BB`, Hyper Mighty G `30BC` |
| 09617 | 23D | Triumphant Grasp `6085 60C9` |
| 09621 | 241 | Ultimate Jecht Shot `6086` |
| 09622 | 242 | Power Wave `608B` |
| 09625 | 245 | *Event Sins0700 (Yu Yevon Battle?)* |
| 09626 | 246 | Command 254 `60F4` |
| 09629 | 249 | Draws sword. `6088` |
| 09630 | 24A | Summon `408D` |
| 09631 | 24B | Summon `408F` |
| 09632 | 24C | Summon `4090` |
| 09633 | 24D | Summon `4092` |
| 09634 | 24E | Negation `60BB 60C5` |
| 09635 | 24F | Hellbiter `60D1` |
| 09636 | 250 | Magic absorbed. `609B` |
| 09637 | 251 |  |
| 09639 | 253 | *Unused Valefor Summon* |
| 09640 | 254 | *??? Ring Of Black Rocks With Swirl Above Them* |
| 09641 | 255 | Aerospark (underwater) `60D8` |
| 09642 | 256 | *Unused Shiva Summon* |
| 09643 | 257 | *Unused Bahamut Summon* |
| 09644 | 258 | *Unused Yojimbo Summon* |
| 09645 | 259 | *Unused Anima Summon* |
| 09646 | 25A | *Unused Magus Summon* |
| 09647 | 25B | Energy Ray (short) `30CE`, Energy Ray (underwater) `60D5` |
| 09648 | 25C | Energy Blast (short) `30CD`, Energy Blast (underwater) `40A6 4128` |
| 09649 | 25D | Hellfire (short) `30D1` |
| 09650 | 25E | Diamond Dust (short) `30D7` |
| 09651 | 25F | Mega Flare (short) `30DA` |
| 09652 | 260 | Oblivion (short) `30DD` |
| 09653 | 261 | Thor's Hammer (short) `30D4`, Thor's Hammer (underwater) `60D9` |
| 09654 | 262 | Zanmato (short) `30E2` |
| 09655 | 263 | Delta Attack (short) `30EA` |
| 09656 | 264 | Hellfire (underwater) `40E6 410D` |
| 09657 | 265 | Thor's Hammer (underwater) `40E7 4112` |
| 09659 | 267 |  |
| 09660 | 268 | *Event Dome0600 Black Column* |
| 09661 | 269 | *Event Dome0600 Death* |
| 09662 | 26A |  |
| 09663 | 26B | Snow Flurry (underwater) `309A`, Black Ice (underwater) `309D` |
| 09664 | 26C |  |
| 09665 | 26D | *Watera????* |
| 09666 | 26E | Death `60CA` |
| 09667 | 26F | Death `60CB` |
| 09668 | 270 | Death `60CC` |
| 09669 | 271 | Death `60CD` |
| 09670 | 272 | Death `60CE` |
| 09671 | 273 | Death `60CF` |
| 09672 | 274 | Death `60D0` |
| 09673 | 275 | Death `60EF` |
| 09674 | 276 | Possessed by Yu Yevon! `60E7` |
| 09675 | 277 | Possessed by Yu Yevon! `60E8` |
| 09676 | 278 | Possessed by Yu Yevon! `60EA` |
| 09677 | 279 | Possessed by Yu Yevon! `60E9` |
| 09678 | 27A | Possessed by Yu Yevon! `60EB` |
| 09679 | 27B | Possessed by Yu Yevon! `60EC` |
| 09680 | 27C | Possessed by Yu Yevon! `60ED` |
| 09681 | 27D | Possessed by Yu Yevon! `60EE` |
| 09682 | 27E | *Event Znkd0801 Explosion/Shatter* |
| 09684 | 280 |  |
| 09685 | 281 | *Event Swin0000 Blue Wibbly Aura* |
| 09688 | 284 | Element Reels (underwater) `3074`, Attack Reels (underwater) `3075`, Status Reels (underwater) `3076`, Aurochs Reels (underwater) `3077` |
| 09689 | 285 | Death `60F2` |
| 09693 | 289 | Power Wave `60D2` |
| 09694 | 28A | Sleeping Powder `2025`, Dream Powder `2026` |
| 09695 | 28B | Sleeping Powder (underwater) `2025`, Dream Powder (underwater) `2026` |
| 09696 | 28C | Silence Grenade `2027` |
| 09697 | 28D | Smoke Bomb `2028` |
| 09698 | 28E | Silence Grenade (underwater) `2027` |
| 09699 | 28F | Smoke Bomb (underwater) `2028` |
| 09700 | 290 | Petrify Grenade `2031` |
| 09701 | 291 | Petrify Grenade (underwater) `2031` |
| 09702 | 292 | *Event Sins0300 Pyreflies (Bfa Death?)* |
| 09703 | 293 | Thrashing `6098` |
| 09704 | 294 | Exits shell. `6099` |
| 09705 | 295 | *Event Mcfr0100 Sparkles* |
| 09706 | 296 | *Title Screen* |
| 09708 | 298 | *Event Mcfr1200 Splash* |
| 09709 | 299 | *Event Mcfr1200 Splash* |
| 09710 | 29A | *Event Mcfr1200 Splash* |
| 09711 | 29B |  |
| 09712 | 29C |  |
| 09713 | 29D | *Event Sins0600 Yu Yevon?* |
| 09714 | 29E | *Game Over* |
| 09715 | 29F | *Game Over 2* |
| 09716 | 2A0 | *[ Death Anim ]* |
| 09717 | 2A1 | *Tanker Explosion* |
| 09718 | 2A2 | Heat Blaster `3095`, Brimstone `3098` |
| 09719 | 2A3 | Snow Flurry `309A`, Black Ice `309D` |
| 09720 | 2A4 | Thunderbolt `309F`, Electroshock `30A2` |
| 09721 | 2A5 | Waterfall `30A4`, Aqua Toxin `30A7` |
| 09722 | 2A6 | Firestorm `3096`, Burning Soul `3097`, Abaddon Flame `3099`, Fire Gem `201C` |
| 09723 | 2A7 | Firestorm (underwater) `3096`, Burning Soul (underwater) `3097`, Abaddon Flame (underwater) `3099`, Fire Gem (underwater) `201C` |
| 09724 | 2A8 | Icefall `309B`, Winter Storm `309C`, Krysta `309E`, Ice Gem `2019` |
| 09725 | 2A9 | Icefall (underwater) `309B`, Winter Storm (underwater) `309C`, Krysta (underwater) `309E`, Ice Gem (underwater) `2019` |
| 09726 | 2AA | Rolling Thunder `30A0`, Lightning Bolt `30A1`, Thunderblast `30A3`, Lightning Gem `201F` |
| 09727 | 2AB | Rolling Thunder (underwater) `30A0`, Lightning Bolt (underwater) `30A1`, Thunderblast (underwater) `30A3`, Lightning Gem (underwater) `201F` |
| 09728 | 2AC | Flash Flood `30A5`, Tidal Wave `30A6`, Dark Rain `30A8`, Water Gem `2022` |
| 09729 | 2AD | Flash Flood (underwater) `30A5`, Tidal Wave (underwater) `30A6`, Dark Rain (underwater) `30A8`, Water Gem (underwater) `2022` |
| 09730 | 2AE | Farplane Wind `2033` |
| 09732 | 2B0 | *Event Zanarkand Overpass Explosion* |
| 09733 | 2B1 | *Event Zanarkand Overpass Explosion* |
| 09734 | 2B2 | Candle of Life `2030` |
| 09735 | 2B3 | Element Reels (language 2) `3074`, Attack Reels (language 2) `3075 312E`, Status Reels (language 2) `3076`, Aurochs Reels (language 2) `3077`, Fire Shot (language 2) `30EF 30F0`, Ice Shot (language 2) `30F1 30F2`, and 7 more |
| 09736 | 2B4 | Element Reels (underwater, language 2) `3074`, Attack Reels (underwater, language 2) `3075 312E`, Status Reels (underwater, language 2) `3076`, Aurochs Reels (underwater, language 2) `3077`, Fire Shot (underwater, language 2) `30EF 30F0`, Ice Shot (underwater, language 2) `30F1 30F2`, and 7 more |
| 09737 | 2B5 | Element Reels (language 5) `3074`, Attack Reels (language 5) `3075 312E`, Status Reels (language 5) `3076`, Aurochs Reels (language 5) `3077`, Fire Shot (language 5) `30EF 30F0`, Ice Shot (language 5) `30F1 30F2`, and 7 more |
| 09738 | 2B6 | Element Reels (underwater, language 5) `3074`, Attack Reels (underwater, language 5) `3075 312E`, Status Reels (underwater, language 5) `3076`, Aurochs Reels (underwater, language 5) `3077`, Fire Shot (underwater, language 5) `30EF 30F0`, Ice Shot (underwater, language 5) `30F1 30F2`, and 7 more |
| 09739 | 2B7 | Element Reels (language 4) `3074`, Attack Reels (language 4) `3075 312E`, Status Reels (language 4) `3076`, Aurochs Reels (language 4) `3077`, Fire Shot (language 4) `30EF 30F0`, Ice Shot (language 4) `30F1 30F2`, and 7 more |
| 09740 | 2B8 | Element Reels (underwater, language 4) `3074`, Attack Reels (underwater, language 4) `3075 312E`, Status Reels (underwater, language 4) `3076`, Aurochs Reels (underwater, language 4) `3077`, Fire Shot (underwater, language 4) `30EF 30F0`, Ice Shot (underwater, language 4) `30F1 30F2`, and 7 more |
| 09741 | 2B9 | Element Reels (languages 0 and 3) `3074`, Attack Reels (languages 0 and 3) `3075 312E`, Status Reels (languages 0 and 3) `3076`, Aurochs Reels (languages 0 and 3) `3077`, Fire Shot (languages 0 and 3) `30EF 30F0`, Ice Shot (languages 0 and 3) `30F1 30F2`, and 7 more |
| 09742 | 2BA | Element Reels (underwater, languages 0 and 3) `3074`, Attack Reels (underwater, languages 0 and 3) `3075 312E`, Status Reels (underwater, languages 0 and 3) `3076`, Aurochs Reels (underwater, languages 0 and 3) `3077`, Fire Shot (underwater, languages 0 and 3) `30EF 30F0`, Ice Shot (underwater, languages 0 and 3) `30F1 30F2`, and 7 more |
| 09743 | 2BB | Full Break `3059` |
| 09744 | 2BC | Extract Power `305A` |
| 09745 | 2BD | Extract Mana `305B` |
| 09746 | 2BE | Extract Speed `305C` |
| 09747 | 2BF | Extract Ability `305D` |
| 09748 | 2C0 | Immolation `411F` |
| 09749 | 2C1 | Obliteration `4120` |
| 09750 | 2C2 | Judgment Day `4121` |
| 09751 | 2C3 | Separation `4122` |
| 09752 | 2C4 | Death `4124` |
| 09753 | 2C5 | Appearance `4123` |
| 09754 | 2C6 |  |
| 09755 | 2C7 |  |
| 09756 | 2C8 |  |
| 09757 | 2C9 |  |
