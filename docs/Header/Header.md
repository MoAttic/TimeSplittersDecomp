<!-- cakeunbake:generated, do not edit by hand -->

[Up](../Home.md)

# Header

Every header of the code and the symbols it declares.

## include/anim_layout.h

Page: [anim_layout](../include/anim_layout.md)

- [anim_layout struct AnimCurUnk58](../include/anim_layout.md#struct-animcurunk58): View of the loaded skeleton record that an animation object points to at offset 0x58, used to read the skeleton slot number.
- [anim_layout struct CurAnim](../include/anim_layout.md#struct-curanim): View of a prop's animation object that exposes the playing and incoming animation ids, their completion flags and the current playback speed.
- [anim_layout struct AnimChrSub](../include/anim_layout.md#struct-animchrsub): View of a character record that exposes the character mode, which decides whether stance variant offsets apply.
- [anim_layout struct AnimChr](../include/anim_layout.md#struct-animchr): View of an animated character prop as read by the current-animation queries. Hazard: curAnimSlot1 and curAnimSlot2 dereference sub without the null test that curAnim and curAnimBases make.
- [anim_layout struct AnimUpdateChr](../include/anim_layout.md#struct-animupdatechr): View of a character record used by animUpdate to test the character mode.
- [anim_layout struct AnimUpdateProp](../include/anim_layout.md#struct-animupdateprop): View of the prop that owns a model instance, used by animUpdate to choose between posing the skeleton and resetting matrices.
- [anim_layout struct AnimUpdateModel](../include/anim_layout.md#struct-animupdatemodel): Model header view giving the number of matrices that animUpdate resets.
- [anim_layout struct AnimUpdateOb](../include/anim_layout.md#struct-animupdateob): View of a model instance passed to animUpdate, holding its model, matrix array, current animation id and owning prop. Hazard: mtx is not null-checked before the identity loop.
- [anim_layout struct CalModel](../include/anim_layout.md#struct-calmodel): Model header as used by the part tree walkers, which find the part table from the part count.
- [anim_layout struct PropState](../include/anim_layout.md#struct-propstate): Playback state of a single animation on a model instance, as sampled by calPropMatrices: animation id, time, root motion and completion.
- [anim_layout struct PropOb](../include/anim_layout.md#struct-propob): View of a prop model instance with one animation, the input of calPropMatrices.
- [anim_layout struct EadTrack](../include/anim_layout.md#struct-eadtrack): One bone or part track of a loaded animation file, giving its sample encoding and sample data.
- [anim_layout struct CalPart](../include/anim_layout.md#struct-calpart): One 80-byte node of a model's part tree, giving its role, matrix and links to child and sibling.
- [anim_layout struct CalDoubleAlt](../include/anim_layout.md#struct-caldoublealt): View of a skeleton record giving its matrix buffer as the second input of fillet blending.
- [anim_layout struct CalDoubleOb](../include/anim_layout.md#struct-caldoubleob): View of a skeletal model instance used to build its fillet matrices.
- [anim_layout struct AnimSlot](../include/anim_layout.md#struct-animslot): Playback state of one of the two animations of a character: id, time, sampled root motion, speed and turn progress.
- [anim_layout struct AnimObject](../include/anim_layout.md#struct-animobject): Animation-related part of a character's model instance: skeleton, current and incoming animation slots and blend timing.
- [anim_layout struct AnimActor](../include/anim_layout.md#struct-animactor): View of a character record with the fields setAnim needs: type, skeletal mode, scale and aim angles.
- [anim_layout struct AnimProp](../include/anim_layout.md#struct-animprop): View of an animated character prop, the subject of setAnim. Hazard: Values of the actor mode above 2 make setAnim use animation id -1, which then indexes pAnimations out of range.
- [anim_layout struct EadSkel](../include/anim_layout.md#struct-eadskel): View of a skeleton record giving its rest pose and slot number to the track sampler.
- [anim_layout struct EadModel](../include/anim_layout.md#struct-eadmodel): View of a model instance giving extractAnimData its skeleton and current animation id.
- [anim_layout struct EarTrack](../include/anim_layout.md#struct-eartrack): Track record of an animation file as read for root motion offsets; same layout as EadTrack.
- [anim_layout struct EarSkel](../include/anim_layout.md#struct-earskel): View of a skeleton record used by the root motion functions to detect the female skeleton.
- [anim_layout struct EarModel](../include/anim_layout.md#struct-earmodel): View of a character's animation object giving its skeleton and current animation id for root motion.
- [anim_layout struct EarChr](../include/anim_layout.md#struct-earchr): View of a character record exposing the model scale used on root motion offsets.
- [anim_layout struct EarOb](../include/anim_layout.md#struct-earob): View of a character prop passed to the root motion functions.
- [anim_layout struct AnimHitReact](../include/anim_layout.md#struct-animhitreact): View of a character prop exposing the hit reaction timer.
- [anim_layout struct AhuSub](../include/anim_layout.md#struct-ahusub): View of a model instance's bone table giving the two matrices twisted by a hit reaction.
- [anim_layout struct AhuCur](../include/anim_layout.md#struct-ahucur): View of a character's animation object that exposes its bone table.
- [anim_layout struct AhuOb](../include/anim_layout.md#struct-ahuob): View of a character prop holding the hit reaction timer and the rotations it produces.
- [anim_layout struct AnimEntry](../include/anim_layout.md#struct-animentry): Header view of a loaded animation file as stored in the pAnimations table.
- [anim_layout struct CalOb](../include/anim_layout.md#struct-calob): Minimal view of a model instance for calGlobalMatrices, which needs only the model header.
- [anim_layout struct Skeleton](../include/anim_layout.md#struct-skeleton): One entry of the skeletons table: working buffers and the file name of a character skeleton.

## include/bg_layout.h

Page: [bg_layout](../include/bg_layout.md)

- [bg_layout struct BgLoadOb](../include/bg_layout.md#struct-bgloadob): Head of a room geometry object inside a level or tile file, as the background loader patches it.
- [bg_layout struct BgGlassList](../include/bg_layout.md#struct-bgglasslist): View of one glass pane as a counted list of 40-byte vertices, used to transform a tile's glass into level space.
- [bg_layout struct BgTileVolume](../include/bg_layout.md#struct-bgtilevolume): Trigger volume record of a map maker tile, seen only for its id and room.
- [bg_layout struct BgVolume](../include/bg_layout.md#struct-bgvolume): A placed trigger volume of a level, with a position, a direction and a heading. Bug: bgTileLoadLevel adds each tile's volume count to bgNumVolumes but never builds levelvolumes, which bgReset left null. On a map maker level whose tiles carry volumes, bgGetVolume reads through a null array.
- [bg_layout struct BgRoomOb](../include/bg_layout.md#struct-bgroomob): View of a room prop's object instance that exposes its layer mask.
- [bg_layout struct BgRoomProp](../include/bg_layout.md#struct-bgroomprop): View of the prop that stands for one room, used while creating the room props.
- [bg_layout struct BgRoomGlassState](../include/bg_layout.md#struct-bgroomglassstate): View of a glass pane as its damage value and its four crack decals. Bug: bgRestart visits room indices 0 to bgNumRooms - 1 although rooms are numbered from 1, so the panes of the last room are not reset.
- [bg_layout struct RoomPlayer](../include/bg_layout.md#struct-roomplayer): View of a player record that exposes the list of rooms that player can currently see.
- [bg_layout struct BgPortalBounds](../include/bg_layout.md#struct-bgportalbounds): Axis-aligned bounding box part of one portal's 48-byte record in portaldata.
- [bg_layout struct BgPortalClip](../include/bg_layout.md#struct-bgportalclip): Per-frame screen rectangle and visibility state part of one portal's record in portaldata.
- [bg_layout struct BgPortalBackFaceState](../include/bg_layout.md#struct-bgportalbackfacestate): View of a portal record in portaldata used by the back face walk.
- [bg_layout struct BgPortalPlayer](../include/bg_layout.md#struct-bgportalplayer): View of the current player record with the camera room and matrices that the portal walk needs.
- [bg_layout struct GlassTexture](../include/bg_layout.md#struct-glasstexture): View of a loaded texture record that exposes the DMA packet which selects the texture.
- [bg_layout struct BgSmashVertex](../include/bg_layout.md#struct-bgsmashvertex): One 40-byte corner of a glass pane, seen for its position only.
- [bg_layout struct BgSmashPane](../include/bg_layout.md#struct-bgsmashpane): A breakable four-cornered glass pane as the collision and breaking code sees it.
- [bg_layout struct BgSwipeProp](../include/bg_layout.md#struct-bgswipeprop): View of the prop making a melee swing, with the fields the glass swipe test uses.
- [bg_layout struct BgMoveDamage](../include/bg_layout.md#struct-bgmovedamage): View of a character model's per-part damage data used to pick a part hit by glass.
- [bg_layout struct BgMoveChr](../include/bg_layout.md#struct-bgmovechr): View of a character's object instance with its part count and damage data.
- [bg_layout struct BgMoveProp](../include/bg_layout.md#struct-bgmoveprop): View of a character's prop used to reach its object instance.
- [bg_layout struct BgMoveChrInfo](../include/bg_layout.md#struct-bgmovechrinfo): View of one 4624-byte character record that exposes the character's prop.
- [bg_layout struct GlassPaneD](../include/bg_layout.md#struct-glasspaned): View of a glass pane as its crack decal slots.
- [bg_layout struct BgGameParms](../include/bg_layout.md#struct-bggameparms): View of the current game settings with the two values that control whether broken glass comes back.
- [bg_layout struct BgGlass](../include/bg_layout.md#struct-bgglass): Common head of a glass pane record: damage value and texture index.
- [bg_layout struct BgRoom](../include/bg_layout.md#struct-bgroom): One room of a level: its geometry object, portal list, collision floors and walls, glass panes and bounds.
- [bg_layout struct BgFloorList](../include/bg_layout.md#struct-bgfloorlist): One collision floor polygon of a room.
- [bg_layout struct BgWall](../include/bg_layout.md#struct-bgwall): One vertical collision wall between two end points with its own top heights.
- [bg_layout struct BgPortal](../include/bg_layout.md#struct-bgportal): A convex polygon opening that joins two rooms for visibility and movement. Hazard: bgPortalDisableFromRooms and bgPortalEnableFromRooms pass the -1 of a failed lookup on as an index, writing through levelportals[-1]. Callers MUST name rooms that share a portal.
- [bg_layout struct BgTilePortal](../include/bg_layout.md#struct-bgtileportal): The room pair at the start of a portal, as tile room renumbering sees it.
- [bg_layout struct BgTransformTile](../include/bg_layout.md#struct-bgtransformtile): Placement of one map maker tile: which tile, where, how rotated, which doors are sealed and how it is lit.
- [bg_layout struct RoomData](../include/bg_layout.md#struct-roomdata): Per-player visibility of one room: portal depth and the screen rectangle it is visible through.
- [bg_layout struct BgTile](../include/bg_layout.md#struct-bgtile): Working record of one loaded map maker tile before it is merged into the level tables.
- [bg_layout struct BgRoomProps](../include/bg_layout.md#struct-bgroomprops): The room prop table: a slot 0 header followed by one prop pointer per room.
- [bg_layout struct BgRoomBB](../include/bg_layout.md#struct-bgroombb): Bounding boxes of one room's floor polygons and of its walls. Bug: bgFloorBBIntersection compares bbmax y with the query maximum y instead of the query minimum, so it rejects rooms whose floors lie below the top of the box.
- [bg_layout struct BgRoomTransform](../include/bg_layout.md#struct-bgroomtransform): View of a tile placement with just the translation and quarter-turn needed to move a room box.
- [bg_layout struct BgChunk](../include/bg_layout.md#struct-bgchunk): Header of one tagged chunk in a saved map maker map.
- [bg_layout struct BgInitialLight](../include/bg_layout.md#struct-bginitiallight): Starting light animation of one room on a map maker level.
- [bg_layout struct BgPoint](../include/bg_layout.md#struct-bgpoint): A three-component point used while comparing two tile border portals.
- [bg_layout struct BgTextureRef](../include/bg_layout.md#struct-bgtextureref): One entry of a level texture list: a texture number that becomes a cache slot, plus load options.
- [bg_layout struct BgClipVertex](../include/bg_layout.md#struct-bgclipvertex): A portal vertex in clip space with its outcode against the current room rectangle.
- [bg_layout struct BgClipPolygon](../include/bg_layout.md#struct-bgclippolygon): A polygon being clipped, as an ordered list of vertex pointers. Hazard: There is room for 20 pointers including the repeated one and clipping does not check it.
- [bg_layout struct GlassVertex](../include/bg_layout.md#struct-glassvertex): One drawable corner of a glass pane: position, texture coordinates and colour.
- [bg_layout struct GlassPanel](../include/bg_layout.md#struct-glasspanel): A glass pane as the renderer sees it: damage value, texture, material and four vertices.
- [bg_layout struct GlassTag](../include/bg_layout.md#struct-glasstag): A source chain DMA tag written into the draw list.
- [bg_layout struct GlassTextureBuffer](../include/bg_layout.md#struct-glasstexturebuffer): View of the current texture cache that exposes its texture records.
- [bg_layout struct BgLineVector](../include/bg_layout.md#struct-bglinevector): A three-float vector used as the surface normal during a room line test.
- [bg_layout struct BgGlassHit](../include/bg_layout.md#struct-bgglasshit): One glass pane crossed by the last line test.

## include/blastring_layout.h

Page: [blastring_layout](../include/blastring_layout.md)

- [blastring_layout struct BlastRing](../include/blastring_layout.md#struct-blastring): One expanding blast ring: its radii, age, rotation and the axis it is turned about. Bug: blastringNew always initialises br[0] but still increments numrings, so further calls expose unfilled slots and more than 5 calls in one ring lifetime index past br. No caller of blastringNew was found.
- [blastring_layout struct RingTag](../include/blastring_layout.md#struct-ringtag): DMA tag written to the display list to chain in the packet of one blast ring.
- [blastring_layout struct BlastRingPlayer](../include/blastring_layout.md#struct-blastringplayer): View of a player record giving the position the blast ring is centred on.

## include/boss_layout.h

Page: [boss_layout](../include/boss_layout.md)

- [boss_layout struct DmaChan](../include/boss_layout.md#struct-dmachan): View of an EE DMA channel register block that exposes the register at offset 0x80.
- [boss_layout struct BossProp](../include/boss_layout.md#struct-bossprop): View of a player's prop with just its flag word, for per-viewport visibility.
- [boss_layout struct BossPlayer](../include/boss_layout.md#struct-bossplayer): View of a player record with the viewport, body prop and matrix the frame loop needs.
- [boss_layout struct BossTag](../include/boss_layout.md#struct-bosstag): A source chain DMA tag as the frame loop writes it into the display list.
- [boss_layout struct BossDbInfo](../include/boss_layout.md#struct-bossdbinfo): Hand-over state of one of the two display list buffers between the CPU and GS threads.
- [boss_layout struct BossParms](../include/boss_layout.md#struct-bossparms): Settings of the next game as built from the command line at boot.

## include/bullet_layout.h

Page: [bullet_layout](../include/bullet_layout.md)

- [bullet_layout struct BulletOb](../include/bullet_layout.md#struct-bulletob): View of a prop owned by a bullet, with the motion fields the mine code drives.
- [bullet_layout struct BulletPart](../include/bullet_layout.md#struct-bulletpart): View of one 80-byte model part record that exposes its point list.
- [bullet_layout struct BulletRoomProp](../include/bullet_layout.md#struct-bulletroomprop): View of a room prop with its object instance, for testing shots against room geometry.
- [bullet_layout struct BulletOwnerProp](../include/bullet_layout.md#struct-bulletownerprop): View of the prop that fired a bullet, with what the first trace needs to find the muzzle side.
- [bullet_layout struct Bullet](../include/bullet_layout.md#struct-bullet): One slot of the fixed pool of shots, grenades, rockets and mines.
- [bullet_layout struct BulletPlayer](../include/bullet_layout.md#struct-bulletplayer): View of an 1820-byte player record that exposes the player's prop for blame.
- [bullet_layout struct BulletChr](../include/bullet_layout.md#struct-bulletchr): View of a 4624-byte character record with its prop and the bullets attached to it.

## include/cam_layout.h

Page: [cam_layout](../include/cam_layout.md)

- [cam_layout struct CamVec](../include/cam_layout.md#struct-camvec): Three-component float vector for camera positions and directions.
- [cam_layout struct CamProp](../include/cam_layout.md#struct-camprop): View of a level prop as the camera sees it: class, flag word and world position.
- [cam_layout struct CamPlayer](../include/cam_layout.md#struct-camplayer): View of the current player record holding the camera angles, projection settings, camera position and matrix pointers.
- [cam_layout struct CamWindow](../include/cam_layout.md#struct-camwindow): View of the global screen window that exposes only its pixel width and height.

## include/car_layout.h

Page: [car_layout](../include/car_layout.md)

- [car_layout struct CarData](../include/car_layout.md#struct-cardata): Per-vehicle driving state of a car prop, as seen by the path followers and the hit handler. Hazard: propNew takes the next slot without a bounds check and levelcars holds 5 slots, so a level MUST NOT create more than 5 vehicles.
- [car_layout struct CarModel](../include/car_layout.md#struct-carmodel): Header of a vehicle's loaded model, giving the sizes of its part table and matrix array.
- [car_layout struct CarObInst](../include/car_layout.md#struct-carobinst): Car code's view of a vehicle's object instance: its model, per-part matrices and part visibility mask.
- [car_layout struct CarObject](../include/car_layout.md#struct-carobject): Car code's overlay of a vehicle Prop.
- [car_layout struct PathNode](../include/car_layout.md#struct-pathnode): One 44-byte node of an absolute vehicle path: a straight leg, a left or right arc, or a stop. Hazard: pathPosUpdateAbs handles only types 0 to 3 and loops forever on any other type while distance remains. An absolute path MUST NOT let it reach another type.
- [car_layout struct PathRelNode](../include/car_layout.md#struct-pathrelnode): One 44-byte node of a relative vehicle path, giving a leg and the speed and attitude to blend towards along it.
- [car_layout struct CarNode](../include/car_layout.md#struct-carnode): Generic view of a 44-byte path node as read by updateData, where the meaning of each parameter depends on the type.
- [car_layout struct CarPathData](../include/car_layout.md#struct-carpathdata): Path-following view of a vehicle's levelcars slot. Bug: In the decreasing-heading arc of pathPosUpdateRel, the negative wrap tests and adjusts the body yaw (0x38) instead of the path heading f48, which was just decreased; the yaw is then recomputed.
- [car_layout struct CarPair](../include/car_layout.md#struct-carpair): Two points trailing behind the articulated vehicle (id 310), used to pull its trailer. Hazard: The tick divides by the distance from each point to its leader without testing for zero.
- [car_layout struct CarTickData](../include/car_layout.md#struct-cartickdata): Per-frame animation view of a vehicle's levelcars slot, used by carPropTick.
- [car_layout struct CarPart](../include/car_layout.md#struct-carpart): One 80-byte record of the part table stored just before a vehicle model header.
- [car_layout struct VehicleVector](../include/car_layout.md#struct-vehiclevector): Three-component float vector for the vehicle hit response.

## include/cartridge_layout.h

Page: [cartridge_layout](../include/cartridge_layout.md)

- [cartridge_layout struct CartridgeProp](../include/cartridge_layout.md#struct-cartridgeprop): Partial view of a world prop as the shell casing code uses it: room, draw flags, model, position, velocity and rotation. Hazard: The struct is shorter than the real prop. addCartridge also writes 1 to the word at byte 0x8c, and both spawn paths read three floats at byte 0x70 of the owner prop as its previous position. Only pointers from the prop system MUST be used as this type.
- [cartridge_layout struct Cartridge](../include/cartridge_layout.md#struct-cartridge): One ejected shell casing in flight, with the state needed to tumble it, bounce it on a floor and expire it.
- [cartridge_layout struct CartridgeGroup](../include/cartridge_layout.md#struct-cartridgegroup): Fixed ring buffer of ten shell casings shared by all shooters. Hazard: cartridgesRestart clears the ring without deleting props; cartridgesEnd MUST run first if the props are still live.
- [cartridge_layout struct MatrixValue](../include/cartridge_layout.md#struct-matrixvalue): A matrix word readable as a float or as a pointer.
- [cartridge_layout enum Motion](../include/cartridge_layout.md#enum-motion): Integer overlay used to zero a casing's velocity and spin words when it comes to rest.
- [cartridge_layout struct CaseHand](../include/cartridge_layout.md#struct-casehand): Hand data of a shooting character as addCartridge reads it: a type code and the two barrel points.
- [cartridge_layout struct CaseModelState](../include/cartridge_layout.md#struct-casemodelstate): First person view data of the firing gun: the view model prop and the two barrel points.
- [cartridge_layout struct CaseGun](../include/cartridge_layout.md#struct-casegun): Per-gun casing ejection parameters.
- [cartridge_layout struct CaseChr](../include/cartridge_layout.md#struct-casechr): View of the shooting character used to find the prop that owns the gun.
- [cartridge_layout struct CartridgePlayer](../include/cartridge_layout.md#struct-cartridgeplayer): View of the current player record that exposes the player's world prop to the casing code.

## include/challenge_layout.h

Page: [challenge_layout](../include/challenge_layout.md)

- [challenge_layout struct GameParms](../include/challenge_layout.md#struct-gameparms): Challenge code's view of the current game setup block: challenge number, game type, result flags and warning state.
- [challenge_layout struct ChallengeRecord](../include/challenge_layout.md#struct-challengerecord): Saved result of one challenge in a player's stats: completion count and best score.
- [challenge_layout struct ChallengePlayerScores](../include/challenge_layout.md#struct-challengeplayerscores): View of a player's stats block that reaches the table of saved challenge records.
- [challenge_layout struct ChallengeProp](../include/challenge_layout.md#struct-challengeprop): View of a character prop as challenge failure checks use it: its character data and health.
- [challenge_layout struct ChallengeCondition](../include/challenge_layout.md#struct-challengecondition): One rule of a challenge: a game quantity, a comparison with a constant and what the outcome means.
- [challenge_layout struct ChallengeDef](../include/challenge_layout.md#struct-challengedef): Static description of one of the 27 challenges: its texts, level, mode, win conditions, weapons, characters and start point.

## include/cheats_layout.h

Page: [cheats_layout](../include/cheats_layout.md)

- [cheats_layout struct CheatsGameParms](../include/cheats_layout.md#struct-cheatsgameparms): View of the global match setup (curgameparms) exposing the game mode and match flags that decide which cheats a level allows.
- [cheats_layout struct cheatsUnlockDef](../include/cheats_layout.md#struct-cheatsunlockdef): Unlock requirement of one cheat, laid out as an unlock set holding exactly one save data condition.

## include/chr.h

Page: [include/chr](../include/chr.md)

- [include/chr struct CnTeam](../include/chr.md#struct-cnteam): One entry of the teamNames table, read by the character code for the team colour.
- [include/chr struct ChrTeamCol](../include/chr.md#struct-chrteamcol): One entry of the teamdata table, pairing a team name word with its display colour.

## include/chr_layout.h

Page: [chr_layout](../include/chr_layout.md)

- [chr_layout struct ChrDef](../include/chr_layout.md#struct-chrdef): One entry of the chrs table describing a character type: name, sounds, models and scale.
- [chr_layout struct ChrLossEntry](../include/chr_layout.md#struct-chrlossentry): Character record viewed as team number and a row of kill counts against every character.
- [chr_layout struct ChrFlag](../include/chr_layout.md#struct-chrflag): View of a flag prop's data giving the team the flag belongs to.
- [chr_layout struct ChrTeamProp](../include/chr_layout.md#struct-chrteamprop): View of a character prop that leads to its character record for team flag updates.
- [chr_layout struct ChrFlagProp](../include/chr_layout.md#struct-chrflagprop): View of a flag prop that leads to its flag data.
- [chr_layout struct ChrMine](../include/chr_layout.md#struct-chrmine): View of a placed mine record giving the character that owns it.
- [chr_layout struct ChrGunClear](../include/chr_layout.md#struct-chrgunclear): View of a character record covering held weapons, carried bag, ammunition and placed mines.
- [chr_layout struct FloorMotion](../include/chr_layout.md#struct-floormotion): Current and previous line segment of a moving floor, used to carry characters along it.
- [chr_layout struct MovingFloor](../include/chr_layout.md#struct-movingfloor): View of a prop a character stands on, giving its movement since the previous update.
- [chr_layout struct FloorChr](../include/chr_layout.md#struct-floorchr): View of a character record holding the floor it stands on.
- [chr_layout struct BbSub](../include/chr_layout.md#struct-bbsub): Vertex data of a model part, as used by the bone fitting and hit test code.
- [chr_layout struct BbPart](../include/chr_layout.md#struct-bbpart): 80-byte model part record with its geometry, as read by findBestBonePos and the character hit tests.
- [chr_layout struct FpSub](../include/chr_layout.md#struct-fpsub): Vertex data of a model part, as used when computing part centres and character bounds.
- [chr_layout struct FpPart](../include/chr_layout.md#struct-fppart): 80-byte model part record as read by findPartCenterPos and initialiseChrBoundingBoxData.
- [chr_layout struct FpModel](../include/chr_layout.md#struct-fpmodel): Model header view giving the part count used to locate the part table.
- [chr_layout struct FpOb](../include/chr_layout.md#struct-fpob): View of a model instance giving its model and current part matrices.
- [chr_layout struct ChrHitShape](../include/chr_layout.md#struct-chrhitshape): Hit volume of one model part, a sphere or a cylinder stored in the space of one bone.
- [chr_layout struct ChrBounds](../include/chr_layout.md#struct-chrbounds): View of a character record used to build its hit shapes and overall bounds.
- [chr_layout struct ChrHitOb](../include/chr_layout.md#struct-chrhitob): Model instance view used by the character hit tests.
- [chr_layout struct ChrHitProp](../include/chr_layout.md#struct-chrhitprop): View of a character prop as the target of line and swipe hit tests.
- [chr_layout struct CnObj](../include/chr_layout.md#struct-cnobj): View of a new character's object instance giving its flag halfword.
- [chr_layout struct CnPad](../include/chr_layout.md#struct-cnpad): Level pad record viewed as a spawn position and facing.
- [chr_layout struct CnProp](../include/chr_layout.md#struct-cnprop): View of a prop while chrNew turns it into a character.
- [chr_layout struct CnChr](../include/chr_layout.md#struct-cnchr): A 4624-byte character record as initialised by chrNew.
- [chr_layout struct RespawnProp](../include/chr_layout.md#struct-respawnprop): View of a character's prop with the fields chrRespawn resets or reads.
- [chr_layout struct ChrSelect](../include/chr_layout.md#struct-chrselect): View of a character record used to assign its team and colour.
- [chr_layout struct SdPad](../include/chr_layout.md#struct-sdpad): Level pad record viewed for its flags when choosing a death animation.
- [chr_layout struct SdSkel](../include/chr_layout.md#struct-sdskel): View of a skeleton record giving its slot number for death animation selection.
- [chr_layout struct SdModel](../include/chr_layout.md#struct-sdmodel): View of a model instance that reaches its skeleton.
- [chr_layout struct SdChr](../include/chr_layout.md#struct-sdchr): Character record fields that decide which death animation plays.
- [chr_layout struct SdProp](../include/chr_layout.md#struct-sdprop): View of a character prop as passed to death animation selection.
- [chr_layout struct ChrScoreEntry](../include/chr_layout.md#struct-chrscoreentry): Character record viewed as team and score.

## include/credits_layout.h

Page: [credits_layout](../include/credits_layout.md)

- [credits_layout struct CreditST](../include/credits_layout.md#struct-creditst): Texture coordinate quadword of one tunnel vertex.
- [credits_layout struct TunnelData](../include/credits_layout.md#struct-tunneldata): One slice of the scrolling credits tunnel: vertices, texture coordinates and colours for 3 layers of 12 quads.
- [credits_layout struct CreditsTextEntry](../include/credits_layout.md#struct-creditstextentry): One entry of the US 1.1 credits script: a text line, a vertical gap, a page break or the end marker.
- [credits_layout struct TunnelPoint](../include/credits_layout.md#struct-tunnelpoint): Control point of the credits tunnel path: centre offset, ring radius and one colour per layer.
- [credits_layout struct Window](../include/credits_layout.md#struct-window): Screen window record used by the credits to set its clip rectangle and centre its pages.
- [credits_layout struct CreditsPreloadTex](../include/credits_layout.md#struct-creditspreloadtex): View of a preload queue entry that exposes the texture number assigned to a queued credits texture.
- [credits_layout struct LocalizedCreditsTextEntry](../include/credits_layout.md#struct-localizedcreditstextentry): One entry of the localised credits script, naming its line by language string index.
- [credits_layout struct CreditTag](../include/credits_layout.md#struct-credittag): DMA source-chain tag written by the credits tunnel renderer to reference a block of data.
- [credits_layout struct CreditTexture](../include/credits_layout.md#struct-credittexture): One 40-byte slot of the texture buffer, of which the credits use only the kick packet pointer.
- [credits_layout struct CreditBuffer](../include/credits_layout.md#struct-creditbuffer): View of the current texture buffer that exposes its table of texture slots.

## include/debugmenu_layout.h

Page: [debugmenu_layout](../include/debugmenu_layout.md)

- [debugmenu_layout struct DeferedResetArg](../include/debugmenu_layout.md#struct-deferedresetarg): GameGameParms-sized argument block for gameDeferedReset, of which the debug menu fills only the level number. Bug: exitlevel sets only mode, so every other member of the copied game parameters, including flags, is uninitialised stack data when gameReset later reads them.
- [debugmenu_layout struct Player](../include/debugmenu_layout.md#struct-player): Debug menu view of a player record, reaching the player's own prop and the camera's viewed prop.
- [debugmenu_layout struct DebugmenuMenuItem](../include/debugmenu_layout.md#struct-debugmenumenuitem): Static definition of one debug menu entry, laid out as the MenuMenuItem that the menu code runs.
- [debugmenu_layout struct DebugmenuMenu](../include/debugmenu_layout.md#struct-debugmenumenu): Static header of one debug menu, laid out as the Menu that the menu code runs.

## include/decal_layout.h

Page: [decal_layout](../include/decal_layout.md)

- [decal_layout struct PropRoom](../include/decal_layout.md#struct-proproom): Room view of a prop, used to choose which room's decal slots and draw list a mark on that prop belongs to.
- [decal_layout struct DecalPoly](../include/decal_layout.md#struct-decalpoly): One convex polygon of a model chunk that a bullet mark can be clipped against: vertex count, face normal and vertex index list.
- [decal_layout struct DecalFace](../include/decal_layout.md#struct-decalface): Collision record of one model chunk: its bounding box, the choice between the part's two geometry sets, and its polygons.
- [decal_layout struct DecalRange](../include/decal_layout.md#struct-decalrange): One chunk descriptor of a model part, read by decal code for the chunk's first vertex and the end-of-list test.
- [decal_layout struct DecalMesh](../include/decal_layout.md#struct-decalmesh): One of the two geometry sets of a model part, seen only for its vertex positions.
- [decal_layout struct DecalPartHeader](../include/decal_layout.md#struct-decalpartheader): Byte view of the first word of a model part record, used to fetch the index of the matrix that places the part.
- [decal_layout struct DecalPart](../include/decal_layout.md#struct-decalpart): One part record of a hit model as decal code sees it: geometry sets, chunk lists, hit mask and collision faces. Hazard: A pointer of this type to the model header is not a part record; only its id field is meaningful.
- [decal_layout struct DecalCreateTarget](../include/decal_layout.md#struct-decalcreatetarget): The model instance that a bullet hit, as recorded by the last line test, with what is needed to mark it. Hazard: The pointer in a queued request is only safe while the instance lives; code that destroys a prop MUST call decalRemoveDecalsFromProp.
- [decal_layout struct Decal](../include/decal_layout.md#struct-decal): One slot of the bullet mark pool: a clipped textured polygon on the world or on a prop. The field set differs between US 1.1 and the other builds. Hazard: A slot index is not a stable handle: the ring overwrites old slots, while bg.c keeps indices for glass panes and later fades or removes whatever then occupies them.
- [decal_layout struct DecalTexName](../include/decal_layout.md#struct-decaltexname): View of a texture preload entry that exposes the texture number assigned to a named decal texture. Hazard: The lookup result is used without a null check; the name MUST have been queued by decalPreload first.
- [decal_layout struct DecalProp](../include/decal_layout.md#struct-decalprop): Prop object fields that decal code reads to accept a hit, convert it into prop space and draw marks that follow the prop. Hazard: Marks keep a pointer to the prop; its owner MUST call decalRemoveDecalsFromProp before the prop is freed or reused.
- [decal_layout struct DecalCreateItem](../include/decal_layout.md#struct-decalcreateitem): A queued request to create a bullet mark on a model, captured at impact time and processed on a later tick.
- [decal_layout struct DecalTex](../include/decal_layout.md#struct-decaltex): Table entry for one of the twelve bullet mark textures: file name, loaded texture number and base size.
- [decal_layout struct Edge](../include/decal_layout.md#struct-edge): A polygon edge that cut a mark while it was clipped, recorded so the mark can be continued on the adjacent surface.
- [decal_layout struct DecalHit](../include/decal_layout.md#struct-decalhit): One surface polygon that the mark being built has to be drawn on, with the projection point and normal to use for it.
- [decal_layout struct DecalPlayer](../include/decal_layout.md#struct-decalplayer): Player object fields that mark drawing needs: the camera position and the world to clip matrix.

## include/demo_layout.h

Page: [demo_layout](../include/demo_layout.md)

- [demo_layout struct DemoStart](../include/demo_layout.md#struct-demostart): Game parameter block, 112 bytes, that demoStart builds on the stack to start a level for demo playback.

## include/dl_layout.h

Page: [dl_layout](../include/dl_layout.md)

- [dl_layout struct ClipTagVif](../include/dl_layout.md#struct-cliptagvif): One prebuilt 48-byte clip-state packet of the display list.
- [dl_layout struct BlendVif](../include/dl_layout.md#struct-blendvif): One prebuilt 80-byte packet that sets a GS blend mode.
- [dl_layout struct DlGsFrame](../include/dl_layout.md#struct-dlgsframe): The 64-bit GS FRAME register value split so that the frame buffer write mask can be replaced.

## include/dmatag.h

Page: [dmatag](../include/dmatag.md)

- [dmatag struct DmaTag](../include/dmatag.md#struct-dmatag): One 16 byte source chain DMA tag of the graphics display list, with the address held as an integer. Hazard: Nothing checks the cursor against the end of the list. dlPushDmaTag keeps only one saved cursor, so redirections MUST NOT be nested.
- [dmatag struct DmaTagPtr](../include/dmatag.md#struct-dmatagptr): The 16 byte DMA tag with its address field typed as a pointer, for code that stores packet pointers directly.

## include/dp_bit_layout.h

Page: [dp_bit_layout](../include/dp_bit_layout.md)

- [dp_bit_layout struct parts](../include/dp_bit_layout.md#struct-parts): Unpacked double-precision number used by the software floating point routines.

## include/dtoa_layout.h

Page: [dtoa_layout](../include/dtoa_layout.md)

- [dtoa_layout struct DtoaBigint](../include/dtoa_layout.md#struct-dtoabigint): Arbitrary-precision integer of the floating-point to string conversion, with a variable-length word array. Hazard: The returned digit string overwrites this header. _dtoa_r restores k and maxwds from DtoaReent.result_k before freeing the block on its next call.
- [dtoa_layout struct DtoaReent](../include/dtoa_layout.md#struct-dtoareent): View of the newlib reentrancy structure giving the string buffer kept between _dtoa_r calls. Hazard: For infinity, NaN and zero, _dtoa_r returns a constant string instead of the buffer; callers MUST NOT write to or free the result.

## include/em_layout.h

Page: [em_layout](../include/em_layout.md)

- [em_layout struct EmTex](../include/em_layout.md#struct-emtex): View of a texture record that exposes its format flags byte.
- [em_layout struct TexSize](../include/em_layout.md#struct-texsize): How textures of one size are packed into GS memory pages.
- [em_layout struct TexPage](../include/em_layout.md#struct-texpage): Allocation state of one GS memory page inside a texture cache.
- [em_layout struct TexCache](../include/em_layout.md#struct-texcache): One texture cache: a range of GS pages with the records and draw packets of the textures loaded into it. Hazard: Slot allocation does not check that nextid stays at 0 or above.
- [em_layout struct EmImage](../include/em_layout.md#struct-emimage): Record of one loaded texture: its size, where it sits in GS memory and the packet that selects it.

## include/enemy_layout.h

Page: [enemy_layout](../include/enemy_layout.md)

- [enemy_layout struct EnemyDropData](../include/enemy_layout.md#struct-enemydropdata): Game record of a bag drop-off prop, exposing the team that owns it.
- [enemy_layout struct EnemyDropProp](../include/enemy_layout.md#struct-enemydropprop): View of a drop-off or bag prop that exposes its game record.
- [enemy_layout struct EnemyProp](../include/enemy_layout.md#struct-enemyprop): View of a prop's flag word as the enemy code updates it.
- [enemy_layout struct EnemyGroup](../include/enemy_layout.md#struct-enemygroup): View of the spawn point that created a character, exposing its live count.
- [enemy_layout struct EnemyChr](../include/enemy_layout.md#struct-enemychr): Per-character AI and combat record, 4624 bytes, for both players and computer characters. Hazard: target is an int that holds a prop address. Only the first 30 bytes of stateName are a string; later words of its 52 bytes are separate fields used by raw offset.
- [enemy_layout struct EnemyInstance](../include/enemy_layout.md#struct-enemyinstance): View of a model instance that exposes its animation rig.
- [enemy_layout struct EnemyPlayer](../include/enemy_layout.md#struct-enemyplayer): Player record as used by the AI: position, prop, camping state and visible rooms. Bug: camptimer is only ever set to 0 (playerCampingDetection and player respawn) and nothing adds time to it, so every test for a timer above 4 fails and camping is never detected.
- [enemy_layout struct EnemyPad](../include/enemy_layout.md#struct-enemypad): Navigation pad record of the loaded level as the AI reads it.
- [enemy_layout struct Enemy](../include/enemy_layout.md#struct-enemy): View of a prop as the AI handles it, both for character bodies and for the objects they target. Hazard: The word at chr points to a character record only for class 8 props; other classes attach their own record there.
- [enemy_layout struct SpawnPoint](../include/enemy_layout.md#struct-spawnpoint): Script-driven spawner entry of a level setup, with its limits and run-time counters. Bug: enemyCreateNPC returns -1 when no character slot is free, but the handler tests only for non-zero, so it then writes chrinfo[-1].group and counts a character that does not exist.
- [enemy_layout struct PatrolInfo](../include/enemy_layout.md#struct-patrolinfo): Level setup record of one scripted patrol-mode character.
- [enemy_layout struct PatrolPath](../include/enemy_layout.md#struct-patrolpath): One patrol route: a list of pads walked in order.
- [enemy_layout struct SpawnSetup](../include/enemy_layout.md#struct-spawnsetup): AI portion of a level setup: scripted characters, patrol paths, event handlers and spawn points.
- [enemy_layout struct EnemyBase](../include/enemy_layout.md#struct-enemybase): A last-stand base that enemies attack: its nearest pad and its prop. Bug: enemyAddToPropList stores before checking the limit, so an eleventh base is written past the end of the array.
- [enemy_layout struct EnemySpawn](../include/enemy_layout.md#struct-enemyspawn): A registered level pickup or drop point: its pad and its prop. Bug: The add functions store before checking the limit, so one entry beyond capacity is written past the end of the array.
- [enemy_layout struct ResetChr](../include/enemy_layout.md#struct-resetchr): View of the last reset word of a character record.
- [enemy_layout struct EpGameParms](../include/enemy_layout.md#struct-epgameparms): View of the game parameters exposing the bot count, character choices and game type.
- [enemy_layout struct EnemyVec](../include/enemy_layout.md#struct-enemyvec): Three-component float vector used for directions and movement steps.
- [enemy_layout struct LinePlayer](../include/enemy_layout.md#struct-lineplayer): View of the current player that exposes its view matrix for debug line drawing.
- [enemy_layout struct DieGun](../include/enemy_layout.md#struct-diegun): View of one 400-byte gun definition with the fields the AI needs.
- [enemy_layout struct NavRoute](../include/enemy_layout.md#struct-navroute): Route request and result for pad-to-pad navigation, as a pair of link stacks.
- [enemy_layout struct NLink](../include/enemy_layout.md#struct-nlink): A 20-byte link between two navigation pads.
- [enemy_layout struct NPad](../include/enemy_layout.md#struct-npad): View of a navigation pad that exposes its hall number.
- [enemy_layout struct ReactParms](../include/enemy_layout.md#struct-reactparms): View of the game parameters that exposes the difficulty of each character.
- [enemy_layout struct AttackRange](../include/enemy_layout.md#struct-attackrange): Engagement distances and burst length of one gun type.
- [enemy_layout struct EnemyTarget](../include/enemy_layout.md#struct-enemytarget): View of a targeted prop: its class and attached record.
- [enemy_layout struct PadExtra](../include/enemy_layout.md#struct-padextra): Per-pad list of the preferred weapon pickups for bots standing there.
- [enemy_layout struct LineTag](../include/enemy_layout.md#struct-linetag): DMA source-chain tag written by the debug line renderer.
- [enemy_layout struct StandAttack](../include/enemy_layout.md#struct-standattack): One batch of attackers inside a last-stand phase.
- [enemy_layout struct StandPhase](../include/enemy_layout.md#struct-standphase): One wave of a last-stand level: its opening delay, batches, repeat count and par time.
- [enemy_layout struct StandSnipers](../include/enemy_layout.md#struct-standsnipers): Sniper spawning settings of a last-stand level.
- [enemy_layout struct StandNPC](../include/enemy_layout.md#struct-standnpc): Level setup entry describing one character that the last-stand handler may spawn. Hazard: The sniper path indexes the gun combo list with item without the -1 check that the wave path makes.

## include/fflush_layout.h

Page: [fflush_layout](../include/fflush_layout.md)

- [fflush_layout struct FILE](../include/fflush_layout.md#struct-file): Newlib stdio stream as fflush sees it: buffer position, mode flags, buffer extent and the write callback that drains it.
- [fflush_layout struct FflushReent](../include/fflush_layout.md#struct-fflushreent): The part of newlib's reentrancy structure that fflush needs: whether stdio has been initialised for it.

## include/findfp_layout.h

Page: [findfp_layout](../include/findfp_layout.md)

- [findfp_layout struct FindfpFILE](../include/findfp_layout.md#struct-findfpfile): newlib stdio stream record as initialised and allocated by findfp.c.
- [findfp_layout struct glue](../include/findfp_layout.md#struct-glue): Link in the list of stdio stream arrays of a reentrancy structure.
- [findfp_layout struct FindfpReent](../include/findfp_layout.md#struct-findfpreent): View of the newlib reentrancy structure covering stdio initialisation and its streams.

## include/fp_bit.h

Page: [fp_bit](../include/fp_bit.md)

- [fp_bit struct fpBitParts](../include/fp_bit.md#struct-fpbitparts): Unpacked single precision value used by the software floating point routines. Hazard: A returned pointer MAY alias an input operand, so it MUST NOT outlive the operands.

## include/front_layout.h

Page: [front_layout](../include/front_layout.md)

- [front_layout struct GVDisp](../include/front_layout.md#struct-gvdisp): One entry of a table that gives display text for particular values of a game variable.
- [front_layout struct FrontGameVar](../include/front_layout.md#struct-frontgamevar): An adjustable setting with range, display rule and change callback, shown as a menu value or slider.
- [front_layout struct Box](../include/front_layout.md#struct-box): One rectangle on a front end page: a selectable and drawable menu element.
- [front_layout struct PageDef](../include/front_layout.md#struct-pagedef): The static description of a front end page: its callbacks and initially focused box.
- [front_layout struct Page](../include/front_layout.md#struct-page): An open page in a player's page stack. Hazard: Boxes of all pages share the player's pool of 128 and nothing checks the total.
- [front_layout struct FrontDef](../include/front_layout.md#struct-frontdef): The complete front end state of one player: page stack, box pool, input flags and pointer.

## include/front_mpg_layout.h

Page: [front_mpg_layout](../include/front_mpg_layout.md)

- [front_mpg_layout struct PageDef40](../include/front_mpg_layout.md#struct-pagedef40): 40-byte record used by the multiplayer front end both as a page definition and as the state of a message zoom box.
- [front_mpg_layout struct PageInfo](../include/front_mpg_layout.md#struct-pageinfo): One entry of a player's open page stack, the multiplayer view of a front end Page.
- [front_mpg_layout struct FrontState](../include/front_mpg_layout.md#struct-frontstate): Per-player front end state, the multiplayer view of FrontDef.
- [front_mpg_layout struct MsgBox](../include/front_mpg_layout.md#struct-msgbox): Message box of one player: its text, wait function and result.
- [front_mpg_layout struct MpgState](../include/front_mpg_layout.md#struct-mpgstate): Global state of the multiplayer front end: mode selection, progress of memory card work and match choices.
- [front_mpg_layout struct CharData](../include/front_mpg_layout.md#struct-chardata): Front end view of a preview character's data block, holding its number and facing.
- [front_mpg_layout struct FrontAnimState](../include/front_mpg_layout.md#struct-frontanimstate): View of the record at offset 0x58 of an object instance, of which the front end reads one mode word.
- [front_mpg_layout struct FrontAnimOb](../include/front_mpg_layout.md#struct-frontanimob): Front end view of the object instance of a preview character, weapon or stage prop.
- [front_mpg_layout struct CharProp](../include/front_mpg_layout.md#struct-charprop): Front end overlay of a Prop used for the preview character, its weapons and its stage prop.
- [front_mpg_layout struct WindowInfo](../include/front_mpg_layout.md#struct-windowinfo): View of the current drawing window: its edges, centre and narrow screen flags.
- [front_mpg_layout struct FontInfo](../include/front_mpg_layout.md#struct-fontinfo): View of the current text font giving its line height.
- [front_mpg_layout struct ChallengeSetup](../include/front_mpg_layout.md#struct-challengesetup): Front end view of one challenge definition.
- [front_mpg_layout struct FrontMpgChrDef](../include/front_mpg_layout.md#struct-frontmpgchrdef): Front end view of one 48-byte character definition.
- [front_mpg_layout struct GameVarUnits](../include/front_mpg_layout.md#struct-gamevarunits): Editable menu option with an optional unit label, a view of the front end MenuVariable.
- [front_mpg_layout struct GameParams](../include/front_mpg_layout.md#struct-gameparams): Front end view of the 112-byte match parameters handed to gameDeferedReset.
- [front_mpg_layout struct MpgSignon](../include/front_mpg_layout.md#struct-mpgsignon): One 2936-byte player profile: name followed by preferences, settings and statistics.
- [front_mpg_layout struct FrontStageCamera](../include/front_mpg_layout.md#struct-frontstagecamera): Front end view of the current player record, giving the camera pose and matrices.
- [front_mpg_layout struct SignonFile](../include/front_mpg_layout.md#struct-signonfile): Layout of the profile file image in the memory card buffer.
- [front_mpg_layout struct FrontStage](../include/front_mpg_layout.md#struct-frontstage): Front end overlay of the backdrop prop (id 497) behind a player's preview character.
- [front_mpg_layout struct LifeStats](../include/front_mpg_layout.md#struct-lifestats): One 396-byte lifetime statistics record of a profile.
- [front_mpg_layout struct StatsOption](../include/front_mpg_layout.md#struct-statsoption): Selector option of the statistics page, a view of a MenuVariable with a choice table.
- [front_mpg_layout struct GunCombo](../include/front_mpg_layout.md#struct-guncombo): Gun combination record, of which the front end reads the name.
- [front_mpg_layout struct FrontMpgMenuItem](../include/front_mpg_layout.md#struct-frontmpgmenuitem): One item of a multiplayer menu, a view of MenusMenuItem.
- [front_mpg_layout struct MenuDef](../include/front_mpg_layout.md#struct-menudef): Header of a multiplayer menu: item count and screen origin.
- [front_mpg_layout struct FrontMpgGvVal](../include/front_mpg_layout.md#struct-frontmpggvval): Value and range part of a menu option variable, as edited by menu items.
- [front_mpg_layout struct MTreeEntry](../include/front_mpg_layout.md#struct-mtreeentry): One level of the menu breadcrumb stack: its title and page definition.
- [front_mpg_layout struct GsDisplay](../include/front_mpg_layout.md#struct-gsdisplay): Bit field layout of the GS DISPLAY register.
- [front_mpg_layout struct GsDispEnv](../include/front_mpg_layout.md#struct-gsdispenv): GS display environment: the privileged register values of one displayed frame.
- [front_mpg_layout struct DispDB](../include/front_mpg_layout.md#struct-dispdb): View of the global display double buffer exposing its two display environments.
- [front_mpg_layout struct SplitMsg](../include/front_mpg_layout.md#struct-splitmsg): Prompt shown to one player over the split screen sign on or stats pages.
- [front_mpg_layout struct StoryEntry](../include/front_mpg_layout.md#struct-storyentry): One story level: its title, level number and the two playable characters.
- [front_mpg_layout struct ChrSelSlot](../include/front_mpg_layout.md#struct-chrselslot): One of the 10 bot slots of the arcade character set.
- [front_mpg_layout struct GmOptions](../include/front_mpg_layout.md#struct-gmoptions): Saved option values of one arcade game mode.
- [front_mpg_layout struct MpgSignonInfo](../include/front_mpg_layout.md#struct-mpgsignoninfo): Storage location of one profile in the main list.
- [front_mpg_layout struct WeaponSetUnlock](../include/front_mpg_layout.md#struct-weaponsetunlock): Stack copy of an unlock definition passed to unlockedEx.
- [front_mpg_layout struct FrontGfxTag](../include/front_mpg_layout.md#struct-frontgfxtag): 16-byte DMA tag appended to the display list to upload data.
- [front_mpg_layout struct WeaponColours](../include/front_mpg_layout.md#struct-weaponcolours): Background colours of the five rows of the weapon set list.
- [front_mpg_layout struct GameModeData](../include/front_mpg_layout.md#struct-gamemodedata): Name and map requirements of one arcade game mode.
- [front_mpg_layout struct CheatList](../include/front_mpg_layout.md#struct-cheatlist): Header of a scrolling menu list, a view of MenuList.
- [front_mpg_layout struct CheatDef](../include/front_mpg_layout.md#struct-cheatdef): One of the 15 cheats: its name, the modes it applies to and its unlock condition.
- [front_mpg_layout struct MapEntry](../include/front_mpg_layout.md#struct-mapentry): Directory entry of one saved map.
- [front_mpg_layout struct MapDirectory](../include/front_mpg_layout.md#struct-mapdirectory): Directory at the start of the memory card map file.
- [front_mpg_layout struct StatsDisplay](../include/front_mpg_layout.md#struct-statsdisplay): One choice of a menu selector: a value and its label.

## include/frontfx_layout.h

Page: [frontfx_layout](../include/frontfx_layout.md)

- [frontfx_layout struct FrontTexInfo](../include/frontfx_layout.md#struct-fronttexinfo): Entry of the loaded texture table, giving a texture's width and height.
- [frontfx_layout struct FrontTexture](../include/frontfx_layout.md#struct-fronttexture): View of a preload entry that yields the texture number of a queued texture. Hazard: frontfxReset does not test the result for null, so each texture MUST have been queued by frontfxPreload.
- [frontfx_layout struct FrontTexBuf](../include/frontfx_layout.md#struct-fronttexbuf): View of the texture buffer that exposes its table of texture sizes.
- [frontfx_layout struct FrontFlares](../include/frontfx_layout.md#struct-frontflares): Table of the lens flare sprites drawn around the front end logo.
- [frontfx_layout struct LogoLayer](../include/frontfx_layout.md#struct-logolayer): One keyframed animation segment of a front end logo layer, interpolating its size and colour over a time window.
- [frontfx_layout struct WaveTag](../include/frontfx_layout.md#struct-wavetag): DMA source chain tag that links one quad of the wavy background into the display list.

## include/frontred.h

Page: [include/frontred](../include/frontred.md)

- [include/frontred struct LevelEntry](../include/frontred.md#struct-levelentry): One row of the temporary level selection menu: the label and the level it selects.
- [include/frontred struct frontredWindow2](../include/frontred.md#struct-frontredwindow2): View of the screen window rectangle used to place the temporary level menu.

## include/fvwrite_layout.h

Page: [fvwrite_layout](../include/fvwrite_layout.md)

- [fvwrite_layout struct FvwriteFILE](../include/fvwrite_layout.md#struct-fvwritefile): View of the newlib stdio stream object as the buffered vector write routine uses it.

## include/fwalk_layout.h

Page: [fwalk_layout](../include/fwalk_layout.md)

- [fwalk_layout struct FwalkFILE](../include/fwalk_layout.md#struct-fwalkfile): Stdio stream record as the stream walker sees it: only the flag word, with the full record size preserved.
- [fwalk_layout struct FwalkGlue](../include/fwalk_layout.md#struct-fwalkglue): Link in the chain of stdio stream blocks walked by _fwalk.
- [fwalk_layout struct FwalkReent](../include/fwalk_layout.md#struct-fwalkreent): View of the newlib reentrancy structure that reaches only its stream block chain.

## include/game.h

Page: [include/game](../include/game.md)

- [include/game struct TeamName](../include/game.md#struct-teamname): Name and colour of one team.
- [include/game struct BagSpawn](../include/game.md#struct-bagspawn): One bag prop placed in the level and the pad recorded for it. Hazard: enemyAddToBagList stops its count at 6 but still writes entry 6, past the end, on any further call.

## include/game_layout.h

Page: [game_layout](../include/game_layout.md)

- [game_layout struct GameGameParms](../include/game_layout.md#struct-gamegameparms): The 112-byte parameters and running counters of a match. Bug: New best story times are flagged with 0x40000000 shifted by the player index, so players 2 and 3 (counted from 0) set no bit.
- [game_layout struct RankEntry](../include/game_layout.md#struct-rankentry): Sorted ranking entry read for its team or character id. Hazard: The ranktable arrays are filled with 8-byte score and id pairs, not with this 16-byte type; code MUST NOT index them through it.
- [game_layout struct LastStandInfo](../include/game_layout.md#struct-laststandinfo): Description of the area of one Last Stand level.
- [game_layout struct ChrInfo](../include/game_layout.md#struct-chrinfo): Game mode view of one 4624-byte character record.
- [game_layout struct EscortData](../include/game_layout.md#struct-escortdata): Data block of the escorted character as the escort mode reads it.
- [game_layout struct EscortObject](../include/game_layout.md#struct-escortobject): Escort mode view of the escorted character's prop.
- [game_layout struct LvSetupProp](../include/game_layout.md#struct-lvsetupprop): One prop record of a level setup, with the fields that mode setup reads.
- [game_layout struct LvSetup](../include/game_layout.md#struct-lvsetup): Level setup header giving the prop record list.
- [game_layout struct RankChallengeChr](../include/game_layout.md#struct-rankchallengechr): One 16-byte character entry of a challenge definition.
- [game_layout struct RankChallenge](../include/game_layout.md#struct-rankchallenge): View of a challenge definition giving its character list.
- [game_layout struct LevelStats](../include/game_layout.md#struct-levelstats): Saved statistics of one level for a profile.
- [game_layout struct ChallengeStats](../include/game_layout.md#struct-challengestats): Saved result of one challenge for a profile.
- [game_layout struct StatusStats](../include/game_layout.md#struct-statusstats): Statistics block of a player profile as updated at match end.
- [game_layout struct StatusChar](../include/game_layout.md#struct-statuschar): Character data view giving the character number.
- [game_layout struct StatusProp](../include/game_layout.md#struct-statusprop): Prop view giving the character data pointer.
- [game_layout struct StatusPlayer](../include/game_layout.md#struct-statusplayer): Player record view used when recording results.
- [game_layout struct BagPad](../include/game_layout.md#struct-bagpad): Level pad record view giving its reference and position.
- [game_layout struct BagData](../include/game_layout.md#struct-bagdata): Data block of a bag prop.
- [game_layout struct BagProp](../include/game_layout.md#struct-bagprop): Game mode view of a bag pickup prop.
- [game_layout struct LsData](../include/game_layout.md#struct-lsdata): Character data view holding the Last Stand out of area deadline.
- [game_layout struct LsProp](../include/game_layout.md#struct-lsprop): Prop view used to test a player against the Last Stand area.
- [game_layout struct LsPlayer](../include/game_layout.md#struct-lsplayer): Player record view used by Last Stand.
- [game_layout struct GameTickFront](../include/game_layout.md#struct-gametickfront): Front end state view used to close the menus when a level ends.
- [game_layout struct BagTagPlayer](../include/game_layout.md#struct-bagtagplayer): Opaque player record used to pass a player to playerMessage.

## include/game_libc.h

Page: [game_libc](../include/game_libc.md)

- [game_libc struct freadFILE](../include/game_libc.md#struct-freadfile): The first two members of a stdio stream, the read pointer and unread count, as fread needs them.

## include/glue_layout.h

Page: [glue_layout](../include/glue_layout.md)

- [glue_layout struct stat](../include/glue_layout.md#struct-stat): C library file status record filled by the system call stubs.

## include/graphdev.h

Page: [graphdev](../include/graphdev.md)

- [graphdev struct gs_params](../include/graphdev.md#struct-gs_params): Video mode settings of the Graphics Synthesizer as last reset, plus the state of its vertical sync handler.

## include/gui_layout.h

Page: [gui_layout](../include/gui_layout.md)

- [gui_layout struct Font](../include/gui_layout.md#struct-font): GUI-side view of the current text font, used only to reach the line height at byte offset 12.
- [gui_layout struct GuiTexBuf](../include/gui_layout.md#struct-guitexbuf): View of the current texture buffer that reaches the table of texture sizes.
- [gui_layout struct GuiWindow](../include/gui_layout.md#struct-guiwindow): GUI-side view of the current view rectangle that menus and HUD code lay themselves out in.

## include/gun_layout.h

Page: [gun_layout](../include/gun_layout.md)

- [gun_layout struct GunFlashOb](../include/gun_layout.md#struct-gunflashob): The draw flags of an object instance, used by the gun code to show and hide muzzle flashes and other parts.
- [gun_layout struct GunFlashInfo](../include/gun_layout.md#struct-gunflashinfo): The gun model prop of a hand, reduced to its object instance pointer.
- [gun_layout struct GunFlashChr](../include/gun_layout.md#struct-gunflashchr): One hand of an armed character: the gun it holds, its loaded rounds, its model prop, the shot timer and the muzzle position. Hazard: info is null or stale when the hand holds no model, so it MUST be checked or known valid before the muzzle flash is touched.
- [gun_layout struct GunSwitchPlayer](../include/gun_layout.md#struct-gunswitchplayer): View of a player record that exposes the preference block used for automatic weapon switching.
- [gun_layout struct GunSwitchProp](../include/gun_layout.md#struct-gunswitchprop): View of a character prop that leads to its player record.
- [gun_layout struct GunChr](../include/gun_layout.md#struct-gunchr): Weapon state of a character: selected combo, both hands, owned combos, reserve ammo and placed remote mines.
- [gun_layout struct GunZoomPlayer](../include/gun_layout.md#struct-gunzoomplayer): View of a player record that receives the two field of view values of a gun.
- [gun_layout struct GunProp](../include/gun_layout.md#struct-gunprop): View of a character prop as the gun code needs it: its object instance and its character record.
- [gun_layout struct GunHand](../include/gun_layout.md#struct-gunhand): A mixed view used by the hand and combo queries: the owner index, selected combo and hand lock of a character, or the hand pointer of a view record. Hazard: gunIds is meaningful only when the pointer is a view record; type and x484 only when it is a character record.
- [gun_layout struct GunPlayer](../include/gun_layout.md#struct-gunplayer): View of one 1820 byte player record used to detect a punch in progress.
- [gun_layout struct GunCurrentPlayer](../include/gun_layout.md#struct-guncurrentplayer): The gun code's view of the current player: index, aim state, field of view, prop and the two first person view records.
- [gun_layout struct GunChrEntry](../include/gun_layout.md#struct-gunchrentry): Entry of the chrinfo array seen only for the character's prop pointer.
- [gun_layout struct GunHandInfo](../include/gun_layout.md#struct-gunhandinfo): The shot sounds of one fire mode inside a gun table entry.
- [gun_layout struct GunSoundInfo](../include/gun_layout.md#struct-gunsoundinfo): View of a gun table entry giving the models to preload and the sounds of both fire modes.
- [gun_layout struct ShotMode](../include/gun_layout.md#struct-shotmode): Parameters of one fire mode as used when a shot is made: bullet type, speed, spread, view kick, shake and rumble.
- [gun_layout struct RemoteMode](../include/gun_layout.md#struct-remotemode): Fire mode parameters read for shots by characters shown from another viewpoint: firing intervals, bullet speed and spread.
- [gun_layout struct EffectMode](../include/gun_layout.md#struct-effectmode): Fire mode parameters copied into each new bullet: its type and damage figures.
- [gun_layout struct GunMode](../include/gun_layout.md#struct-gunmode): The 136 byte record of one fire mode, readable through the shot, remote or effect parameter views.
- [gun_layout struct GunInfo](../include/gun_layout.md#struct-guninfo): One 400 byte entry of the gun table: ammo type, clip size, zoom values, two fire modes and shot timing.
- [gun_layout struct ComboPair](../include/gun_layout.md#struct-combopair): One selectable weapon setup: its strength rank and the guns held in each hand.
- [gun_layout struct AmmoInfo](../include/gun_layout.md#struct-ammoinfo): Per ammo type limit on carried rounds.
- [gun_layout struct GcuProp](../include/gun_layout.md#struct-gcuprop): View of a small prop the gun code creates and moves: hand held guns, ejected shells and bullet models.
- [gun_layout struct FuseSeg](../include/gun_layout.md#struct-fuseseg): The 80 byte vertex record that precedes a model's segment list: a vertex count and the vertex array. Hazard: Vertex indices from the gun table are not range checked against count.
- [gun_layout struct FuseOb](../include/gun_layout.md#struct-fuseob): View of a gun model prop as the animation code needs it: instance data, position and rotation.
- [gun_layout struct ReloadState](../include/gun_layout.md#struct-reloadstate): First person view record of one hand, seen by the fire and reload code. Hazard: playerFireShots and gunUpdateParts read the same memory through other types, so offsets MUST stay aligned across these views.
- [gun_layout struct HandCaseRec](../include/gun_layout.md#struct-handcaserec): View of a hand record giving its gun prop and the two barrel points of casing ejection.
- [gun_layout struct CaseFireState](../include/gun_layout.md#struct-casefirestate): First person view record as casing ejection uses it: the gun prop, barrel points, kick offset and owner.
- [gun_layout struct GunCaseRec](../include/gun_layout.md#struct-guncaserec): View of a gun table entry giving the model vertices that mark the ejection port and direction.
- [gun_layout struct ShotGun](../include/gun_layout.md#struct-shotgun): View of a gun table entry giving the model indices used for muzzle effects.
- [gun_layout struct ShotState](../include/gun_layout.md#struct-shotstate): First person view record as a shot updates it: model offsets, recoil, shake, muzzle flash and shot count.
- [gun_layout struct ShotVector](../include/gun_layout.md#struct-shotvector): A three float vector wrapped in a struct so it can be initialised and copied as one value.
- [gun_layout struct FireMode](../include/gun_layout.md#struct-firemode): Ammo cost and view reaction of a fire mode as read when the trigger is pulled.
- [gun_layout struct ChrShooter](../include/gun_layout.md#struct-chrshooter): Character record of a computer controlled shooter: its index, kind, target and aiming data.
- [gun_layout struct ChrShotModel](../include/gun_layout.md#struct-chrshotmodel): Object instance of a character prop as aiming uses it: model data, part matrices and the bone index table.
- [gun_layout struct ChrShotProp](../include/gun_layout.md#struct-chrshotprop): World prop as computer controlled firing sees it, either the shooter or its target. Bug: When deciding whether the shooter is within 2.5 units of the target, gunChrFire uses the X difference for all three axes, so Y and Z separation are ignored.
- [gun_layout struct RemoteSegment](../include/gun_layout.md#struct-remotesegment): Vertex record of a model used for remote shots, holding muzzle points.
- [gun_layout struct RemoteModel](../include/gun_layout.md#struct-remotemodel): Object instance of a prop that fires a remote shot: segment data, part matrices and muzzle flash flags.
- [gun_layout struct RemotePlayer](../include/gun_layout.md#struct-remoteplayer): View of a player controlling a turret, giving the aim basis and locked target.
- [gun_layout struct RemoteOwner](../include/gun_layout.md#struct-remoteowner): Prop that controls a turret, reduced to its player pointer.
- [gun_layout struct RemoteState](../include/gun_layout.md#struct-remotestate): Per turret firing state: owner, next barrel and flash pulses.
- [gun_layout struct RemoteProp](../include/gun_layout.md#struct-remoteprop): World prop firing a shot that is simulated for other viewpoints.
- [gun_layout struct NtgShot](../include/gun_layout.md#struct-ntgshot): The part of a hand record that bullet creation reads: gun index and launch position.
- [gun_layout struct NtgModel](../include/gun_layout.md#struct-ntgmodel): Bone index table of a thrower's model, reduced to the hand part.
- [gun_layout struct NtgOb](../include/gun_layout.md#struct-ntgob): Object instance of a grenade thrower: its part matrices and bone table.
- [gun_layout struct NtgChr](../include/gun_layout.md#struct-ntgchr): First word of a thrower's character record, its character index.
- [gun_layout struct NtgProp](../include/gun_layout.md#struct-ntgprop): Shooter or thrower prop as bullet creation reads it.
- [gun_layout struct FireEffect](../include/gun_layout.md#struct-fireeffect): Bullet record as gunFire initialises it: visuals, motion, damage figures, model props, particles and ownership.
- [gun_layout struct FireActor](../include/gun_layout.md#struct-fireactor): Character record of a shooter as bullet creation updates it: last shot data and placed mines.
- [gun_layout struct FireState](../include/gun_layout.md#struct-firestate): View record of a local shot as bullet creation reads it: launch position and hold time.
- [gun_layout struct ResetGunSub](../include/gun_layout.md#struct-resetgunsub): First person gun prop as the view reset touches it: its instance and rotation.
- [gun_layout struct ResetGun](../include/gun_layout.md#struct-resetgun): First person view record of one hand: state machine, model prop, animation offsets and reload and fire bookkeeping.
- [gun_layout struct ResetGunOwner](../include/gun_layout.md#struct-resetgunowner): Hand record seen only for its shot timer during a view reset.
- [gun_layout struct PartsState](../include/gun_layout.md#struct-partsstate): First person view record as the part animation integrates it: offsets, recoil, spin, shake, kick angles and rumble.
- [gun_layout struct PartsMode](../include/gun_layout.md#struct-partsmode): Damping and kick animation constants of one fire mode.
- [gun_layout struct PartsInfo](../include/gun_layout.md#struct-partsinfo): View of a gun table entry giving the animation constants, the animated parts and the shot timing.
- [gun_layout struct FuseGun](../include/gun_layout.md#struct-fusegun): View record reduced to the first person gun prop, for placing fuse sparks.
- [gun_layout struct FusePlayer](../include/gun_layout.md#struct-fuseplayer): View of the current player giving its index and view matrix.
- [gun_layout struct GcuHand](../include/gun_layout.md#struct-gcuhand): Hand record as model setup uses it: gun index, clips and hand held prop.
- [gun_layout struct GcuSub](../include/gun_layout.md#struct-gcusub): Attachment points of a character model for the two hands.
- [gun_layout struct GcuObj](../include/gun_layout.md#struct-gcuobj): Object instance of a character, reduced to its attachment table.
- [gun_layout struct GcuPos](../include/gun_layout.md#struct-gcupos): Character prop reduced to its position.
- [gun_layout struct GcuChr](../include/gun_layout.md#struct-gcuchr): Character record as model setup uses it: selected combo, both hands and the world prop.
- [gun_layout struct GcuOwner](../include/gun_layout.md#struct-gcuowner): Character prop that carries gun models.
- [gun_layout struct GcuGun](../include/gun_layout.md#struct-gcugun): Gun table entry reduced to its model numbers, with the 400 byte stride.
- [gun_layout struct CpgOb](../include/gun_layout.md#struct-cpgob): First person gun prop as it is set up after creation.
- [gun_layout struct CpgPlayer](../include/gun_layout.md#struct-cpgplayer): Current player view used to create a first person gun and set the field of view.
- [gun_layout struct CpgInfo](../include/gun_layout.md#struct-cpginfo): Gun table entry as gun creation reads it: both model numbers and the zoom values.
- [gun_layout struct TickPlayer](../include/gun_layout.md#struct-tickplayer): Current player view used by gunTick for weapon switching, walk bob and the two view records.

## include/hud.h

Page: [include/hud](../include/hud.md)

- [include/hud struct HudTeamData](../include/hud.md#struct-hudteamdata): View of a team table entry that exposes its colour.

## include/hud_layout.h

Page: [hud_layout](../include/hud_layout.md)

- [hud_layout struct HudParms](../include/hud_layout.md#struct-hudparms): Per-player HUD state: pickup message, health meter memory, flash timers, score popup and banner message.
- [hud_layout struct HudPlayer](../include/hud_layout.md#struct-hudplayer): View of the player record with the number, position, heading and death state the HUD reads.
- [hud_layout struct HudFont](../include/hud_layout.md#struct-hudfont): View of the selected font that exposes its line height.
- [hud_layout struct HudTexInfo](../include/hud_layout.md#struct-hudtexinfo): One 40-byte texture buffer slot, of which the HUD reads the dimensions.
- [hud_layout struct HudProp](../include/hud_layout.md#struct-hudprop): View of a prop that exposes its attached game record.
- [hud_layout struct HudBagData](../include/hud_layout.md#struct-hudbagdata): View of a carried bag's record that exposes its team.
- [hud_layout struct HudPlayerData](../include/hud_layout.md#struct-hudplayerdata): View of the player's character record that exposes the carried bag.
- [hud_layout struct HudPlayerFull](../include/hud_layout.md#struct-hudplayerfull): View of the player record that exposes the player's prop.
- [hud_layout struct HudTexName](../include/hud_layout.md#struct-hudtexname): View of a preload entry that exposes the texture number assigned to a queued texture.
- [hud_layout struct HudGun](../include/hud_layout.md#struct-hudgun): View of one 400-byte gun definition with its ammunition type and clip capacity.
- [hud_layout struct HudItem](../include/hud_layout.md#struct-huditem): One prop entry of an arcade level setup, scanned to choose the bag icon.
- [hud_layout struct HudSetup](../include/hud_layout.md#struct-hudsetup): View of an arcade level setup that exposes its prop list.
- [hud_layout struct HudLSData](../include/hud_layout.md#struct-hudlsdata): View of the player's character record with the colour and score shown in the score boxes.
- [hud_layout struct RadarProp](../include/hud_layout.md#struct-radarprop): View of a prop's flags and position for radar plotting.
- [hud_layout struct RadarChr](../include/hud_layout.md#struct-radarchr): View of a 4624-byte character record with the data the radar needs.
- [hud_layout struct HudEscort](../include/hud_layout.md#struct-hudescort): View of the escort table that exposes the first escorted prop.
- [hud_layout struct HudTexBuf](../include/hud_layout.md#struct-hudtexbuf): View of the current texture buffer that exposes its slot table.
- [hud_layout struct HudWindow](../include/hud_layout.md#struct-hudwindow): Screen window record the HUD uses to lay itself out for full or split screen.
- [hud_layout struct HudCombo](../include/hud_layout.md#struct-hudcombo): One weapon combination as the HUD reads it; the words are 32-bit in US 1.1 and 16-bit in the other builds.
- [hud_layout struct HudAmmo](../include/hud_layout.md#struct-hudammo): Ammunition type table entry giving its HUD icon.
- [hud_layout struct RadarSpot](../include/hud_layout.md#struct-radarspot): One radar blip in polar form relative to the player.

## include/image_layout.h

Page: [image_layout](../include/image_layout.md)

- [image_layout struct RGBHeader](../include/image_layout.md#struct-rgbheader): Header and decode work area of an SGI image being converted. Hazard: buffers has 5 slots and openRgb fills zsize + 1 of them without a check; images MUST NOT have more than 4 channels.
- [image_layout struct Image](../include/image_layout.md#struct-image): Decoded texture image produced by the image loader.

## include/imageproc_layout.h

Page: [imageproc_layout](../include/imageproc_layout.md)

- [imageproc_layout struct ImageRect](../include/imageproc_layout.md#struct-imagerect): The active screen window as the full screen effects read it: pixel bounds, width and half sizes. Bug: ipFishEye centres its vertical warp on cy (half the height) and ignores y1, so the effect is misplaced in a window whose top edge is not 0.

## include/impure_layout.h

Page: [impure_layout](../include/impure_layout.md)

- [impure_layout struct ImpureGlue](../include/impure_layout.md#struct-impureglue): Head link of the stdio stream block chain as embedded in the static C library state.
- [impure_layout struct reent](../include/impure_layout.md#struct-reent): Layout used to define impure_data, the single static newlib reentrancy state of the program.

## include/ingame.h

Page: [include/ingame](../include/ingame.md)

- [include/ingame struct IgmParms](../include/ingame.md#struct-igmparms): Per player state of the in game pause and results menu: the current tab, the page shown under each tab and the menu status flags.
- [include/ingame struct SavedControls](../include/ingame.md#struct-savedcontrols): Snapshot of one player's button bindings, copied as a block so a custom control edit can be cancelled.

## include/ingame_layout.h

Page: [ingame_layout](../include/ingame_layout.md)

- [ingame_layout struct MenuPage](../include/ingame_layout.md#struct-menupage): Partial view of a front end page as the in game menu sees it, exposing only the focused item id.
- [ingame_layout struct IgmItem](../include/ingame_layout.md#struct-igmitem): Definition of one in game menu page as stored under a tab: its tick callback and the item focused on entry.
- [ingame_layout struct IgmPlayer](../include/ingame_layout.md#struct-igmplayer): View of a player record as used by the in game menus: control profile, live button bindings and death state.
- [ingame_layout struct IngameGameParms](../include/ingame_layout.md#struct-ingamegameparms): View of the global match setup (curgameparms) with the challenge number, game type and result flags the in game menu uses.
- [ingame_layout struct GameVar](../include/ingame_layout.md#struct-gamevar): Editable option value of an in game menu, with its range, value labels, change callback and slider placement.
- [ingame_layout struct IgmWindow](../include/ingame_layout.md#struct-igmwindow): View of the active screen window used to lay out in game menu text in pixels.
- [ingame_layout struct IgmFront](../include/ingame_layout.md#struct-igmfront): View of a player's front end state as the in game menu uses it: navigation input bits, repeat amount and page stack depth.
- [ingame_layout struct IgmFont](../include/ingame_layout.md#struct-igmfont): View of the current font exposing the line height used to space menu text.
- [ingame_layout struct ControlItem](../include/ingame_layout.md#struct-controlitem): One item of an in game control menu: its label, focus id, behaviour flags, linked variable or page and the neighbours for navigation. Hazard: var is a GameVar pointer or a page pointer depending on flags; callers MUST check flags and the item kind before using it.
- [ingame_layout struct ControlList](../include/ingame_layout.md#struct-controllist): Scrolling list block inside an in game menu: item count, visible row count, per player scroll position and the items.
- [ingame_layout struct RankChr](../include/ingame_layout.md#struct-rankchr): View of a character record holding the name, colour, team and per opponent score counts shown in the rankings table.
- [ingame_layout struct RankProp](../include/ingame_layout.md#struct-rankprop): View of a player's prop used only to reach its character record for the rankings table.
- [ingame_layout struct SetupMenu](../include/ingame_layout.md#struct-setupmenu): Header of a standard menu (item count and layout origin) used for the in game setup and preferences menus.
- [ingame_layout struct IgmChallenge](../include/ingame_layout.md#struct-igmchallenge): View of a challenge definition exposing its title and description texts for the in game challenge page.
- [ingame_layout struct IgmStats](../include/ingame_layout.md#struct-igmstats): View of a player's saved statistics used to show the best result of the current challenge.
- [ingame_layout struct DscLevel](../include/ingame_layout.md#struct-dsclevel): Best completion times of one story level as laid out inside the save data.
- [ingame_layout struct DscStats](../include/ingame_layout.md#struct-dscstats): View of the save statistics exposing the story level best times.
- [ingame_layout struct EscortState](../include/ingame_layout.md#struct-escortstate): View of the escorted character's prop exposing the value that reaches zero when the escort dies.
- [ingame_layout struct EscortInfo](../include/ingame_layout.md#struct-escortinfo): View of the global escort pointer table, whose first entry is the escorted prop. Hazard: drawEscortCompleted dereferences state without a null check when the objective was not completed.
- [ingame_layout struct DlsChr](../include/ingame_layout.md#struct-dlschr): View of a character record exposing the kill count shown as the last stand score.
- [ingame_layout struct DlsProp](../include/ingame_layout.md#struct-dlsprop): View of a player's prop used by the last stand screen to reach the character record.
- [ingame_layout struct DlsPlayer](../include/ingame_layout.md#struct-dlsplayer): View of the current player record used by the last stand screen to reach the player's prop.

## include/joy_layout.h

Page: [joy_layout](../include/joy_layout.md)

- [joy_layout struct Controller](../include/joy_layout.md#struct-controller): State of one pad slot: port and slot, connection state machine, buttons with their edges, stick bytes, dead zone and rumble bytes. Hazard: dma is the buffer handed to scePadPortOpen, so the array MUST stay at its aligned static address while the port is open.

## include/libc_stdlib.h

Page: [libc_stdlib](../include/libc_stdlib.md)

- [libc_stdlib struct vfscanfFILE](../include/libc_stdlib.md#struct-vfscanffile): Leading fields of a newlib FILE, the only part of the stream that the input formatter reads directly.

## include/libdma_layout.h

Page: [libdma_layout](../include/libdma_layout.md)

- [libdma_layout struct channel](../include/libdma_layout.md#struct-channel): Register block of one Emotion Engine DMA channel, with each register on a 16-byte boundary. Bug: sceDmaRestart clears the start bit 0x100 exactly as sceDmaPause does, so it does not restart a paused channel.
- [libdma_layout struct environment](../include/libdma_layout.md#struct-environment): Global DMA controller settings applied with sceDmaPutEnv.

## include/libpad.h

Page: [libpad](../include/libpad.md)

- [libpad struct pad_data](../include/libpad.md#struct-pad_data): EE side bookkeeping for one controller port and slot of the pad library. Hazard: frames is written by the IOP by DMA; it MUST be 64 byte aligned, hold two frames and stay valid while the port is open.

## include/libscf.h

Page: [libscf](../include/libscf.md)

- [libscf struct config](../include/libscf.md#struct-config): System configuration values that a T10K development unit uses in place of the console's OSD settings.

## include/loading_layout.h

Page: [loading_layout](../include/loading_layout.md)

- [loading_layout struct LoadingDemoStart](../include/loading_layout.md#struct-loadingdemostart): A zeroed game setup block used by the loading screen to start the attract demo, with only the level filled in.
- [loading_layout struct LoadingPlayer](../include/loading_layout.md#struct-loadingplayer): View of the current player record that gives the viewport rectangle for the loading screen.
- [loading_layout struct LoadRect](../include/loading_layout.md#struct-loadrect): View of the screen window used to centre and anchor the loading screen text.
- [loading_layout struct TexName](../include/loading_layout.md#struct-texname): View of a preload entry that yields the texture number of a loading screen image. Hazard: The lookup result is not tested for null, so the images MUST have been queued by loadingPreload.
- [loading_layout struct MenuFont](../include/loading_layout.md#struct-menufont): View of the current font that exposes its line height.

## include/lv_layout.h

Page: [lv_layout](../include/lv_layout.md)

- [lv_layout struct MmFileInfo](../include/lv_layout.md#struct-mmfileinfo): Start of the header chunk of a loaded user map, read for the map's music choice. Hazard: mmfileGetInfo returns null for a buffer that is not a valid map, and lvGetTuneNum does not check for it.
- [lv_layout struct LvPlayer](../include/lv_layout.md#struct-lvplayer): Player object as the level loop sees it: screen window, state, prop and view matrix.
- [lv_layout struct LvAttachment](../include/lv_layout.md#struct-lvattachment): Prop attached to a character, such as a held item, seen only for its flag word.
- [lv_layout struct LvCharacter](../include/lv_layout.md#struct-lvcharacter): Character record seen only for the three props attached to it.
- [lv_layout struct LvProp](../include/lv_layout.md#struct-lvprop): Player prop seen only for its link to the character record.
- [lv_layout struct LvTag](../include/lv_layout.md#struct-lvtag): DMA tag written at gfxtag to chain a packet into the frame's display list.
- [lv_layout struct LvTexture](../include/lv_layout.md#struct-lvtexture): Texture preload entry seen for the assigned texture number (US 1.1 only). Hazard: The lookup result is not checked for null.
- [lv_layout struct LvWindow](../include/lv_layout.md#struct-lvwindow): View of the global screen window used to lay out the US 1.1 loading screen text.
- [lv_layout struct LvSoundPosition](../include/lv_layout.md#struct-lvsoundposition): World position of a looping ambient sound of a level.

## include/lvsetup_layout.h

Page: [lvsetup_layout](../include/lvsetup_layout.md)

- [lvsetup_layout struct LvTsParms](../include/lvsetup_layout.md#struct-lvtsparms): View of the game settings with the active team flags, used when preloading a tile set level.
- [lvsetup_layout struct LvTileSetSetup](../include/lvsetup_layout.md#struct-lvtilesetsetup): The level setup block as it is built at run time for a map maker level.
- [lvsetup_layout struct TilePads](../include/lvsetup_layout.md#struct-tilepads): Header of a map maker tile's pad file, with its pad records following. Hazard: lvCreateTileSetSetup ends the program with exit(-1) when an item names a pad that the file does not have.
- [lvsetup_layout struct LvGun](../include/lvsetup_layout.md#struct-lvgun): View of a 400-byte gun definition with the pickup props and ammunition of the gun.
- [lvsetup_layout struct LastStandSpawn](../include/lvsetup_layout.md#struct-laststandspawn): One 24-byte character entry of a level setup, used as a Last Stand wave spawn.
- [lvsetup_layout struct LastStandLevel](../include/lvsetup_layout.md#struct-laststandlevel): View of a level setup with its character entry list.
- [lvsetup_layout struct LastStandCharacter](../include/lvsetup_layout.md#struct-laststandcharacter): View of a 4624-byte character record with the pad it occupies.
- [lvsetup_layout struct SpawnPad](../include/lvsetup_layout.md#struct-spawnpad): One spawn point of a level setup: when it exists and who may use it.
- [lvsetup_layout struct SpawnLevel](../include/lvsetup_layout.md#struct-spawnlevel): View of a level setup with its spawn point list.
- [lvsetup_layout struct LvsetupPlayer](../include/lvsetup_layout.md#struct-lvsetupplayer): View of an 1820-byte player record with the position and view direction used to hide spawns.
- [lvsetup_layout struct LvsetupLvSetupProp](../include/lvsetup_layout.md#struct-lvsetuplvsetupprop): A placed object of a level setup as pad resolution and prop creation see it.
- [lvsetup_layout struct LvSetupExtref](../include/lvsetup_layout.md#struct-lvsetupextref): A 16-byte setup entry that refers to a pad, used for spawn points.
- [lvsetup_layout struct LvsetupLvSetup](../include/lvsetup_layout.md#struct-lvsetuplvsetup): View of a level setup with the two arrays whose pad numbers need resolving.
- [lvsetup_layout struct LvEffect](../include/lvsetup_layout.md#struct-lveffect): One special effect placed by a level setup.
- [lvsetup_layout struct LvPreA](../include/lvsetup_layout.md#struct-lvprea): One simple object of a level setup, gated by create flags.
- [lvsetup_layout struct LvPreB](../include/lvsetup_layout.md#struct-lvpreb): One pickup of a level setup: what it is, where it goes and how it lies.
- [lvsetup_layout struct LvPreC](../include/lvsetup_layout.md#struct-lvprec): One door of a level setup, placed inside a background volume.
- [lvsetup_layout struct LvPreD](../include/lvsetup_layout.md#struct-lvpred): One vehicle of a level setup with the arguments of its constructor.
- [lvsetup_layout struct LvPreE](../include/lvsetup_layout.md#struct-lvpree): One remote controlled prop of a level setup, such as a turret, with its aiming limits.
- [lvsetup_layout struct LvPreSetup](../include/lvsetup_layout.md#struct-lvpresetup): The 112-byte level setup table: the object arrays of a level and its effects.
- [lvsetup_layout struct LvPreParms](../include/lvsetup_layout.md#struct-lvpreparms): View of the game settings with the active team flags, used for team base placeholders.
- [lvsetup_layout struct LvItemDef](../include/lvsetup_layout.md#struct-lvitemdef): Definition of one placeable map maker item, as level setup sees it.
- [lvsetup_layout struct LvGunCombo](../include/lvsetup_layout.md#struct-lvguncombo): One weapon set choice: the gun it gives and the gun paired with it.
- [lvsetup_layout struct LvPad](../include/lvsetup_layout.md#struct-lvpad): A level pad as spawn selection sees it: its reference, flags and position.

## include/makebuf_layout.h

Page: [makebuf_layout](../include/makebuf_layout.md)

- [makebuf_layout struct MakebufReent](../include/makebuf_layout.md#struct-makebufreent): View of the C library reentrancy structure that reaches its exit cleanup hook.
- [makebuf_layout struct MakebufStat](../include/makebuf_layout.md#struct-makebufstat): File status block as stream buffer setup needs it: only the file mode.

## include/mcard.h

Page: [include/mcard](../include/mcard.md)

- [include/mcard struct sceMcIconSys](../include/mcard.md#struct-scemciconsys): Contents of the icon.sys file that tells the PS2 browser how to title, light and animate a memory card save.
- [include/mcard struct CardDirEntry](../include/mcard.md#struct-carddirentry): One memory card directory entry as returned by sceMcGetDir.

## include/mcseq_layout.h

Page: [mcseq_layout](../include/mcseq_layout.md)

- [mcseq_layout struct MenuItem](../include/mcseq_layout.md#struct-menuitem): A menu item handled as eight words, so that the memory card screens can copy a template and set its label.
- [mcseq_layout struct McseqWindow](../include/mcseq_layout.md#struct-mcseqwindow): View of the global window used by the memory card screens to size their clip area and boxes.
- [mcseq_layout struct McseqFrontDef](../include/mcseq_layout.md#struct-mcseqfrontdef): View of the current front end state used to push and pop the memory card page.
- [mcseq_layout struct McseqPageDef](../include/mcseq_layout.md#struct-mcseqpagedef): Page definition of the memory card screen, laid over the front end's PageDef.
- [mcseq_layout struct McZoomBox](../include/mcseq_layout.md#struct-mczoombox): View of an animated zoom box as used to lay out the memory card dialog.

## include/menu_layout.h

Page: [menu_layout](../include/menu_layout.md)

- [menu_layout struct MenuMenuItem](../include/menu_layout.md#struct-menumenuitem): One row of an in-game or debug menu: its label, screen placement and action. Hazard: xref or yref MUST be set when the alignment mode uses the end of the reference range, since the reference size is otherwise uninitialised.
- [menu_layout struct Menu](../include/menu_layout.md#struct-menu): Header of a menu page; its items follow it directly in memory. Hazard: menuStart does not check the stack depth, so at most ten menus MAY be open at once.
- [menu_layout struct MenuPlayer](../include/menu_layout.md#struct-menuplayer): View of the current player with the controller number and aiming crosshair.
- [menu_layout struct MenuWindow](../include/menu_layout.md#struct-menuwindow): View of the screen window record used to place menus.

## include/menus_layout.h

Page: [menus_layout](../include/menus_layout.md)

- [menus_layout struct MenusMenuItem](../include/menus_layout.md#struct-menusmenuitem): One entry of a standard front end menu: caption, position, behaviour flags, attached data and focus neighbours. Hazard: stdMenutick does not check the item found for a dir id; every nonzero id in dir MUST name an item of the same menu.
- [menus_layout struct MenuList](../include/menus_layout.md#struct-menulist): Scrolling sub-list of a menu: a fixed header followed by its items. Hazard: stdMenutick stores numitems minus the visible row count into an unsigned byte at the last item; a list SHOULD have at least as many items as visible rows.
- [menus_layout struct MenusMenu](../include/menus_layout.md#struct-menusmenu): Top level table of a standard menu: item count, origin and items.
- [menus_layout struct MenusMenuFont](../include/menus_layout.md#struct-menusmenufont): Font record seen only for its line height.
- [menus_layout struct MenusWindow](../include/menus_layout.md#struct-menuswindow): View of the global screen window used to place and size menu items.
- [menus_layout struct MenusBox](../include/menus_layout.md#struct-menusbox): Laid out rectangle of one front end element with its focus id and draw callback.
- [menus_layout struct MenusPage](../include/menus_layout.md#struct-menuspage): One open page on a player's front end stack as the standard menu code sees it.
- [menus_layout struct MenusFrontDef](../include/menus_layout.md#struct-menusfrontdef): Per player front end state as the standard menu code sees it: player index and input flags.
- [menus_layout struct menusMenuChoice](../include/menus_layout.md#struct-menusmenuchoice): One value to caption pair of a menu variable's choice table.
- [menus_layout struct MenuVariable](../include/menus_layout.md#struct-menuvariable): An adjustable integer setting shown by a menu item, with its range, captions, change hook and drawing offsets.

## include/misc_layout.h

Page: [misc_layout](../include/misc_layout.md)

- [misc_layout struct SortItem](../include/misc_layout.md#struct-sortitem): An 8-byte record ordered by its leading integer key.

## include/mm_dialogs_layout.h

Page: [mm_dialogs_layout](../include/mm_dialogs_layout.md)

- [mm_dialogs_layout struct DialogFrontState](../include/mm_dialogs_layout.md#struct-dialogfrontstate): The current front end record as the map maker dialogs use it: page stack, input mode flags and pointer position.
- [mm_dialogs_layout struct MmPadIcon](../include/mm_dialogs_layout.md#struct-mmpadicon): View of a pad marker prop that reaches its model instance so that the marker model can be swapped.
- [mm_dialogs_layout struct ZoomProp](../include/mm_dialogs_layout.md#struct-zoomprop): Prop fields that the tile preview writes to place, spin and show the tile model, pad markers and aim circle.
- [mm_dialogs_layout struct ZoomPlayer](../include/mm_dialogs_layout.md#struct-zoomplayer): Player record seen for its two camera matrices, used to project pad markers to the screen.
- [mm_dialogs_layout enum CursorType](../include/mm_dialogs_layout.md#enum-cursortype): Cursor image number of the map maker pointer.
- [mm_dialogs_layout struct CursorPos](../include/mm_dialogs_layout.md#struct-cursorpos): A saved pointer position and cursor image. Hazard: A push can leave the stack position at 10, and a pop from there writes entry 10, one past the array.
- [mm_dialogs_layout struct Tile](../include/mm_dialogs_layout.md#struct-tile): Built in map maker tile as the dialogs see it: footprint, level count, cell data and next rotation.
- [mm_dialogs_layout struct MmPalette](../include/mm_dialogs_layout.md#struct-mmpalette): The sixteen light colours of the map maker, copied as one block.
- [mm_dialogs_layout struct NtInfo](../include/mm_dialogs_layout.md#struct-ntinfo): Style shared by dialog text boxes: layout flags and colours.
- [mm_dialogs_layout struct NtBox](../include/mm_dialogs_layout.md#struct-ntbox): A front end box as the map maker dialogs fill and draw it: rectangle, draw callback, text and style.
- [mm_dialogs_layout struct NtFont](../include/mm_dialogs_layout.md#struct-ntfont): Font record seen only for its line height.
- [mm_dialogs_layout struct NtWindow](../include/mm_dialogs_layout.md#struct-ntwindow): The global screen window as the map maker dialogs read it: bounds, centre and size in pixels.
- [mm_dialogs_layout struct CursorBox](../include/mm_dialogs_layout.md#struct-cursorbox): The focused front end box as the map maker cursor sees it, used to frame it.
- [mm_dialogs_layout struct PadInfo](../include/mm_dialogs_layout.md#struct-padinfo): An item pad of the tile shown in the zoomed preview, with its marker prop and last preview position.
- [mm_dialogs_layout struct ZtPropDef](../include/mm_dialogs_layout.md#struct-ztpropdef): View of a prop table entry that reaches the loaded model and model file of the marker props.
- [mm_dialogs_layout struct ZtPreload](../include/mm_dialogs_layout.md#struct-ztpreload): Preload entry of a tile pad file, seen for the loaded data pointer. Hazard: The lookup result is not checked for null; the file MUST have been queued by zoomtilePreload.
- [mm_dialogs_layout struct SpiItem](../include/mm_dialogs_layout.md#struct-spiitem): Placed map item as the preview reads it: the pad it sits on and its type.
- [mm_dialogs_layout struct GuiVtx](../include/mm_dialogs_layout.md#struct-guivtx): Untextured vertex of a shaded triangle strip: colour and screen position.
- [mm_dialogs_layout struct ColourPage](../include/mm_dialogs_layout.md#struct-colourpage): An open map maker dialog page as its tick function sees it: focused id and box array.
- [mm_dialogs_layout struct ColourBox](../include/mm_dialogs_layout.md#struct-colourbox): Front end box seen for its rectangle and id by the tile and palette swatch draw callbacks.
- [mm_dialogs_layout struct Brick](../include/mm_dialogs_layout.md#struct-brick): Stand-in map object used to draw a tile choice with the map's tile drawing code; only the level is set.
- [mm_dialogs_layout struct ZtItemDef](../include/mm_dialogs_layout.md#struct-ztitemdef): Entry of the map item definition table, seen for the item's name. The name is a pointer on US 1.1 and a string number elsewhere.
- [mm_dialogs_layout struct StartLabel](../include/mm_dialogs_layout.md#struct-startlabel): One value and caption pair of the start weapon choice table.
- [mm_dialogs_layout struct ZPI](../include/mm_dialogs_layout.md#struct-zpi): The zoomed tile view's page record as its tick function sees it.
- [mm_dialogs_layout struct ZtObj](../include/mm_dialogs_layout.md#struct-ztobj): A placed map tile object as the zoomed view needs it: rotation and tile shape.

## include/mm_draw_layout.h

Page: [mm_draw_layout](../include/mm_draw_layout.md)

- [mm_draw_layout struct MmDrawFront](../include/mm_draw_layout.md#struct-mmdrawfront): View of the front-end state with the page count and on-screen cursor used by the map editor's 2D view.
- [mm_draw_layout struct FbTile](../include/mm_draw_layout.md#struct-fbtile): Shape of a map editor tile: cell grids per level and the doors on its edges.
- [mm_draw_layout struct Item](../include/mm_draw_layout.md#struct-item): One item placed on a map editor tile, in a singly linked list.
- [mm_draw_layout struct FbObj](../include/mm_draw_layout.md#struct-fbobj): An object placed in the map editor, such as a room tile, with its position, rotation and items.
- [mm_draw_layout struct MmLightInfo](../include/mm_draw_layout.md#struct-mmlightinfo): Light setting of a placed tile: its light type and phase.
- [mm_draw_layout struct MmWindow](../include/mm_draw_layout.md#struct-mmwindow): View of the screen window record giving the active rectangle of the map editor.

## include/mm_files.h

Page: [mm_files](../include/mm_files.md)

- [mm_files struct MapDirEntry](../include/mm_files.md#struct-mapdirentry): One saved map in the memory card map directory: its name, save time and data block.
- [mm_files struct MapDir](../include/mm_files.md#struct-mapdir): Directory at the start of the map save file on the memory card.
- [mm_files struct FileItem](../include/mm_files.md#struct-fileitem): One row of the map editor's load and save page, in menu item form.

## include/mm_main_layout.h

Page: [mm_main_layout](../include/mm_main_layout.md)

- [mm_main_layout struct MmTileDef](../include/mm_main_layout.md#struct-mmtiledef): Shape of one map editor tile in one rotation: cell grids and doors.
- [mm_main_layout struct MmObj](../include/mm_main_layout.md#struct-mmobj): One object of an edited map as mm_main.c views it, in practice a placed tile; same record as MMObj.
- [mm_main_layout struct MmTileLight](../include/mm_main_layout.md#struct-mmtilelight): Light settings part of a placed tile.
- [mm_main_layout struct MmMainFront](../include/mm_main_layout.md#struct-mmmainfront): Map editor view of the front end input state.
- [mm_main_layout struct MmLassoFront](../include/mm_main_layout.md#struct-mmlassofront): View of the pointer position as whole pixels.
- [mm_main_layout struct MmMargins](../include/mm_main_layout.md#struct-mmmargins): Rectangle limiting the editor pointer.
- [mm_main_layout struct MmItemN](../include/mm_main_layout.md#struct-mmitemn): One item placed on a tile; same record as MMItem.
- [mm_main_layout struct MapChunk](../include/mm_main_layout.md#struct-mapchunk): Header of one chunk of a saved map. Hazard: mmSaveMapFile writes without a buffer limit, and mmBackupMap tests the 8 KB size only after writing. mmLoadMapFile follows sizes until the end tag without bounds checks.
- [mm_main_layout struct MapHeader](../include/mm_main_layout.md#struct-mapheader): Payload of the header chunk of a saved map.
- [mm_main_layout struct MapTile](../include/mm_main_layout.md#struct-maptile): 36-byte saved record of one tile, followed by its item records.
- [mm_main_layout struct MapItem](../include/mm_main_layout.md#struct-mapitem): Saved record of one item on a tile.

## include/mm_menus_layout.h

Page: [mm_menus_layout](../include/mm_menus_layout.md)

- [mm_menus_layout struct ZoomBox](../include/mm_menus_layout.md#struct-zoombox): View of one animated zoom box of the front end, giving the current frame rectangle and the frames left in its opening animation.
- [mm_menus_layout struct EditorMenuEntry](../include/mm_menus_layout.md#struct-editormenuentry): One item of a static map editor menu: its label and position, focus id, behaviour flags, linked data and the focus targets for the four directions.
- [mm_menus_layout struct EditorPage](../include/mm_menus_layout.md#struct-editorpage): View of one open front end page slot as the map editor menu callbacks see it: definition, focused item and the boxes built this frame.
- [mm_menus_layout struct EditorFrontCtl](../include/mm_menus_layout.md#struct-editorfrontctl): View of the current player's front end state (FrontDef) used by the map editor menus: page stack, input flags and the overlay draw callback.
- [mm_menus_layout struct EditorWinGeom](../include/mm_menus_layout.md#struct-editorwingeom): View of the global screen window giving the origin and centre used to place editor menu graphics.
- [mm_menus_layout struct MmTextBox](../include/mm_menus_layout.md#struct-mmtextbox): View of the current on-screen keyboard state giving its result flags and title.
- [mm_menus_layout struct TextBox](../include/mm_menus_layout.md#struct-textbox): View of a front end box as built for a menu item, read by the item draw functions.
- [mm_menus_layout struct MenuChoice](../include/mm_menus_layout.md#struct-menuchoice): One named value of a menu variable: the value and the text shown for it.
- [mm_menus_layout struct MenuValue](../include/mm_menus_layout.md#struct-menuvalue): A menu variable as the item renderer sees it: current value, range, names and fixed layout of the value text and its arrows.
- [mm_menus_layout struct FrontBox](../include/mm_menus_layout.md#struct-frontbox): The rectangle of a front end box, as returned by frontGetBox to the editor draw functions.
- [mm_menus_layout struct MenuBox](../include/mm_menus_layout.md#struct-menubox): View of the header of a scrolling menu list as menutick uses it to keep the focused item in view.
- [mm_menus_layout struct GvVal](../include/mm_menus_layout.md#struct-gvval): The leading words of an adjustable menu variable: current value, range and behaviour bits.
- [mm_menus_layout struct IBx](../include/mm_menus_layout.md#struct-ibx): A front end box as the editor writes it: rectangle, focus id, draw callback and the item and label it shows.
- [mm_menus_layout struct IIt](../include/mm_menus_layout.md#struct-iit): A menu item definition as the box builder reads it: label, position offsets, id, flags and linked data.
- [mm_menus_layout struct IPt](../include/mm_menus_layout.md#struct-ipt): A pen position in pixels used while stacking menu item boxes.
- [mm_menus_layout struct EditorMenuBlock](../include/mm_menus_layout.md#struct-editormenublock): Header of a scrolling list inside a menu, followed by its item definitions.
- [mm_menus_layout struct MenuLayout](../include/mm_menus_layout.md#struct-menulayout): Header of a static map editor menu: item count and origin, followed by the item definitions.
- [mm_menus_layout struct MmStr12](../include/mm_menus_layout.md#struct-mmstr12): A 12 byte block used to copy the default map name by structure assignment.
- [mm_menus_layout struct MapFileMenu](../include/mm_menus_layout.md#struct-mapfilemenu): Header of the load and save file list menu, giving its item count and screen origin.
- [mm_menus_layout struct FileBox](../include/mm_menus_layout.md#struct-filebox): View of a front end box used to place file list highlights and time stamps.
- [mm_menus_layout struct PadObject](../include/mm_menus_layout.md#struct-padobject): View of a placed map object that exposes only its item list and list link.
- [mm_menus_layout struct PadItem](../include/mm_menus_layout.md#struct-paditem): View of one item placed on a tile pad: which pad it is on and its item type.
- [mm_menus_layout struct EditorPadSlot](../include/mm_menus_layout.md#struct-editorpadslot): View of the tile pad the player is aiming at, giving access to its pad record. Hazard: aimpadinfo is null when nothing is aimed at; padactPageTick checks it on the load path but dereferences it on the set and remove paths without a check.
- [mm_menus_layout struct ItemDef](../include/mm_menus_layout.md#struct-itemdef): Static description of one placeable pad item type: name, limit group, map colour and prop. Bug: padactPageTick starts the previous type at -1 and subtracts it from the group counts when it is non zero, so placing on an empty pad reads itemdefs[-1] and decrements counts outside its 10 entries, while replacing item type 0 is not subtracted.
- [mm_menus_layout struct MapResetParms](../include/mm_menus_layout.md#struct-mapresetparms): Game parameter block used to leave the map editor through a deferred game reset.

## include/mm_objs_layout.h

Page: [mm_objs_layout](../include/mm_objs_layout.md)

- [mm_objs_layout struct TileDef](../include/mm_objs_layout.md#struct-tiledef): Map editor object code's view of a tile definition, exposing its build cost and next rotation. Hazard: link is null until mmMakeTileRotations has built the rotation chain; mmNewTile dereferences it unchecked.
- [mm_objs_layout struct ObjItemRec](../include/mm_objs_layout.md#struct-objitemrec): Definition of one kind of map editor item: its display name and limit group.
- [mm_objs_layout struct MMItem](../include/mm_objs_layout.md#struct-mmitem): One item placed on a map editor tile, kept in a singly linked list per object. Hazard: mmFreeItem puts the item on the free list even when it was not found on the given object, so an item MUST NOT be freed twice.
- [mm_objs_layout struct MMObj](../include/mm_objs_layout.md#struct-mmobj): One object of a map editor map, in practice a placed tile with its items. Hazard: mmNewTile does not check mmAllocObject for a null result and writes through it.

## include/mm_tiles_layout.h

Page: [mm_tiles_layout](../include/mm_tiles_layout.md)

- [mm_tiles_layout struct DoorSlot](../include/mm_tiles_layout.md#struct-doorslot): One doorway on the edge of a map editor tile, in cell coordinates.
- [mm_tiles_layout struct TileCell](../include/mm_tiles_layout.md#struct-tilecell): Grid description of one map editor tile: its size, per level wall cells and doorways. Hazard: The arena allocation is not bounds checked.

## include/mm_types.h

Page: [mm_types](../include/mm_types.md)

- [mm_types struct TileDoor](../include/mm_types.md#struct-tiledoor): A doorway of a map maker tile: its side, cell position, level and width.
- [mm_types struct TilePad](../include/mm_types.md#struct-tilepad): Position of one item type on a map maker tile.
- [mm_types struct PadBlock](../include/mm_types.md#struct-padblock): The item positions of one tile shape. Hazard: The lookup loops read pads[i].type before testing i against count, and use pads[count] when no type matches.
- [mm_types struct LightType](../include/mm_types.md#struct-lighttype): One selectable light type of the map maker: its display name and type code.

## include/mmfile_layout.h

Page: [mmfile_layout](../include/mmfile_layout.md)

- [mmfile_layout struct BuiltinMap](../include/mmfile_layout.md#struct-builtinmap): One sample map shipped with the game: its display name and file.
- [mmfile_layout struct FileDirSlot](../include/mmfile_layout.md#struct-filedirslot): The map directory entry under the field names mmfile.c uses; the record is MapDirEntry.
- [mmfile_layout struct FileDirTable](../include/mmfile_layout.md#struct-filedirtable): The map directory as mmfile.c manipulates it; the same memory as MapDir. Hazard: mmfileGetFreeBlock uses each entry's block as an index into a 100 byte array without checking it.
- [mmfile_layout struct FileMagicHeader](../include/mmfile_layout.md#struct-filemagicheader): The eight bytes that open a saved map image.
- [mmfile_layout struct MapFile](../include/mmfile_layout.md#struct-mapfile): A whole saved map image of 8192 bytes, used to bound the walk over its chunks.
- [mmfile_layout struct FileMagicChunk](../include/mmfile_layout.md#struct-filemagicchunk): Header of one tagged chunk in a saved map image. Hazard: size comes from the file and is added to the read pointer without a range check other than the loop condition.
- [mmfile_layout struct MapFileObject](../include/mmfile_layout.md#struct-mapfileobject): A 36-byte saved tile record, read only for its item count.
- [mmfile_layout struct MapFileItem](../include/mmfile_layout.md#struct-mapfileitem): A four-byte saved item record that follows its tile.
- [mmfile_layout struct FilePreloadReq](../include/mmfile_layout.md#struct-filepreloadreq): View of a preload entry used to copy a built in map. Hazard: The copy length is not checked against the 8188 bytes of the map buffer that were cleared for it.

## include/move_layout.h

Page: [move_layout](../include/move_layout.md)

- [move_layout struct RoomDef](../include/move_layout.md#struct-roomdef): Movement code's view of a room prop's object instance, used for the room's floor and wall layer mask.
- [move_layout struct RoomRef](../include/move_layout.md#struct-roomref): Movement code's view of a room prop, used to reach its object instance.
- [move_layout struct SlideChr](../include/move_layout.md#struct-slidechr): Movement code's view of a character record, holding the cached floor and collision results of its last move.
- [move_layout struct MoveTag](../include/move_layout.md#struct-movetag): One 16 byte DMA tag written into the graphics tag list for the debug cylinder.
- [move_layout struct FloorVert](../include/move_layout.md#struct-floorvert): One corner of a floor polygon in world space.
- [move_layout struct Floor](../include/move_layout.md#struct-floor): A walkable floor polygon with a layer mask and a variable number of corners. Hazard: verts is declared with one element but holds nverts; sizeof(Floor) MUST NOT be used to size or step over one.

## include/mprec.h

Page: [mprec](../include/mprec.md)

- [mprec struct bigint](../include/mprec.md#struct-bigint): An unsigned multiple precision integer with a separate sign, used for exact decimal and binary floating point conversion. Hazard: _Balloc may return null, and growing a number can replace its block, so callers MUST use the pointer returned by the mprec routine.

## include/mprec_layout.h

Page: [mprec_layout](../include/mprec_layout.md)

- [mprec_layout struct MprecBigint](../include/mprec_layout.md#struct-mprecbigint): The variable length big number block that mprec.c allocates, computes with and recycles. Hazard: _multadd replaces the block when it outgrows maxwds and does not check the new allocation for null; its argument MUST NOT be used after the call.
- [mprec_layout struct MprecReent](../include/mprec_layout.md#struct-mprecreent): View of the C library reentrancy structure exposing the two caches of the big number routines. Hazard: The free list array has 16 entries and _Balloc and _Bfree do not check k against it.

## include/music_layout.h

Page: [music_layout](../include/music_layout.md)

- [music_layout struct MusicGameVar](../include/music_layout.md#struct-musicgamevar): View of a 40-byte game variable that exposes its current value.

## include/newlib_reent.h

Page: [newlib_reent](../include/newlib_reent.md)

- [newlib_reent struct __sbuf](../include/newlib_reent.md#struct-__sbuf): Base and size of a stream buffer in the Newlib file structure.
- [newlib_reent struct __tm](../include/newlib_reent.md#struct-__tm): Broken down calendar time as stored in the Newlib reentrancy structure.
- [newlib_reent struct _rand48](../include/newlib_reent.md#struct-_rand48): State of the 48 bit random generator family in the Newlib reentrancy structure.
- [newlib_reent struct _mbstate_t](../include/newlib_reent.md#struct-_mbstate_t): Conversion state of the multibyte character functions.
- [newlib_reent struct __sFILE](../include/newlib_reent.md#struct-__sfile): The Newlib 1.8.2 stream structure, declared here so that the reentrancy structure has its full size.
- [newlib_reent struct _atexit](../include/newlib_reent.md#struct-_atexit): Block of registered exit functions in the Newlib reentrancy structure.
- [newlib_reent struct _glue](../include/newlib_reent.md#struct-_glue): Link in the list of stream arrays.
- [newlib_reent struct _reent](../include/newlib_reent.md#struct-_reent): The per context state of the C library: error number, standard streams, locale, conversion caches, signal handlers and streams.

## include/ob_layout.h

Page: [ob_layout](../include/ob_layout.md)

- [ob_layout struct ObBgLight](../include/ob_layout.md#struct-obbglight): A light record stored in a model part, used to light objects placed in the level.
- [ob_layout struct ObGeometry](../include/ob_layout.md#struct-obgeometry): The packet and vertex position arrays that start one geometry set of a model part.
- [ob_layout struct OgProp](../include/ob_layout.md#struct-ogprop): Prop flag word as instance drawing reads it.
- [ob_layout struct ObPart](../include/ob_layout.md#struct-obpart): One part record of a loaded model: hierarchy links, chunk lists, lights and two geometry sets.
- [ob_layout struct ObTexInfo](../include/ob_layout.md#struct-obtexinfo): One entry of a model's texture list.
- [ob_layout struct ObLightOwner](../include/ob_layout.md#struct-oblightowner): Prop fields that bullet and explosion lighting reads and caches: id and last explosion light.
- [ob_layout struct ObInstDel](../include/ob_layout.md#struct-obinstdel): The words of a model instance that are cleared to delete it.
- [ob_layout struct ObTex](../include/ob_layout.md#struct-obtex): Model header fields that track loading of the model's textures.
- [ob_layout struct ObPreloadInfo](../include/ob_layout.md#struct-obpreloadinfo): Preload entry of a model file, seen for the loaded data.
- [ob_layout struct ObPreloadTail](../include/ob_layout.md#struct-obpreloadtail): Model header seen only for its textures loaded flag.
- [ob_layout struct ObFlashState](../include/ob_layout.md#struct-obflashstate): Instance of a muzzle flash prop, seen for its part mask.
- [ob_layout struct ObFlash](../include/ob_layout.md#struct-obflash): Muzzle flash prop of a hand, seen for its instance pointer.
- [ob_layout struct ObHand](../include/ob_layout.md#struct-obhand): One hand of a player as lighting reads it: flash prop and position.
- [ob_layout struct ObPlayer](../include/ob_layout.md#struct-obplayer): Player record as object lighting sees it: velocity, both hands and the inverse view matrix.
- [ob_layout struct ObBullet](../include/ob_layout.md#struct-obbullet): A light emitting bullet as instance lighting sees it: colour and position.
- [ob_layout struct ObModel](../include/ob_layout.md#struct-obmodel): Header of a loaded model, located after its array of part records.
- [ob_layout struct ObInst](../include/ob_layout.md#struct-obinst): One placed instance of a model: owner prop and drawing overrides. Hazard: obInstNew does not check the slot count against max_instances.
- [ob_layout struct Light](../include/ob_layout.md#struct-light): Lighting view of a light record: position, direction, colour and intensity.
- [ob_layout struct LightTest](../include/ob_layout.md#struct-lighttest): A candidate light for one point with its offset and squared distance.
- [ob_layout struct Lighting](../include/ob_layout.md#struct-lighting): Prop fields that cache the two nearest lights of its instance.
- [ob_layout struct LitInst](../include/ob_layout.md#struct-litinst): Instance view used by the light search to reach the owner's light cache.
- [ob_layout struct LightSource](../include/ob_layout.md#struct-lightsource): Prop fields that instance lighting reads: kind, id, position, yaw and light preset.
- [ob_layout struct LightInstance](../include/ob_layout.md#struct-lightinstance): Instance view used to compute and store its per frame lighting.
- [ob_layout struct ObChunkRange](../include/ob_layout.md#struct-obchunkrange): Chunk descriptor seen for the first packet and first vertex when bounds are computed.
- [ob_layout struct ObBounds](../include/ob_layout.md#struct-obbounds): Axis aligned bounding box in part space.
- [ob_layout struct ObPolygon](../include/ob_layout.md#struct-obpolygon): A convex collision polygon: vertex count, normal and vertex index list.
- [ob_layout struct ObChunkBounds](../include/ob_layout.md#struct-obchunkbounds): Collision record of one model chunk: bounding box and merged polygons.
- [ob_layout struct ObMerge](../include/ob_layout.md#struct-obmerge): Working state of the three pass polygon merge over the chunks of one part.
- [ob_layout struct RlPart](../include/ob_layout.md#struct-rlpart): Model part record as twenty pointer sized words for relocation.
- [ob_layout struct ObDmaGeometry](../include/ob_layout.md#struct-obdmageometry): The six vertex arrays of one geometry set.
- [ob_layout struct ObVifChunk](../include/ob_layout.md#struct-obvifchunk): Descriptor of one draw chunk of a model part.
- [ob_layout struct ObVifPart](../include/ob_layout.md#struct-obvifpart): Model part record as the graphics list builders read it.
- [ob_layout struct ObDmaTag](../include/ob_layout.md#struct-obdmatag): Source chain DMA tag that references a block of quadwords.
- [ob_layout struct ObTexture](../include/ob_layout.md#struct-obtexture): Texture buffer record seen for its selection packet.
- [ob_layout struct ObTextureBuffer](../include/ob_layout.md#struct-obtexturebuffer): Current texture buffer seen for its texture records.
- [ob_layout struct ObDmaEntry](../include/ob_layout.md#struct-obdmaentry): Chunk descriptor seen for the vertex range and terminator, used to size a part's vertex colour copy.
- [ob_layout struct ObDmaPart](../include/ob_layout.md#struct-obdmapart): Model part record seen for its chunk lists and vertex colour arrays, for double buffering.
- [ob_layout struct ObDoubleBuffer](../include/ob_layout.md#struct-obdoublebuffer): Instance view holding per frame DMA lists and vertex colour buffers, so that colours can change while the last frame draws.
- [ob_layout struct PsTexEntry](../include/ob_layout.md#struct-pstexentry): Chunk descriptor seen for its texture index and terminator.
- [ob_layout struct PsPart](../include/ob_layout.md#struct-pspart): Model part record seen for its hierarchy links and chunk lists while texture indices are shifted.
- [ob_layout struct ObBones](../include/ob_layout.md#struct-obbones): Bone to part matrix mapping of a skinned model, with two saved bone matrices.
- [ob_layout struct ObSkeleton](../include/ob_layout.md#struct-obskeleton): Skeleton slot seen for its animation file name.
- [ob_layout struct ObSkeletalModel](../include/ob_layout.md#struct-obskeletalmodel): Prop table entry as instance creation reads it: model, skeleton number and cached bones.
- [ob_layout struct ObSkeletonInstance](../include/ob_layout.md#struct-obskeletoninstance): Instance view of the skeleton and bone mapping pointers.
- [ob_layout struct ObInstAnim](../include/ob_layout.md#struct-obinstanim): Animation state of an instance as reset when a new animation is set.
- [ob_layout struct OgModel](../include/ob_layout.md#struct-ogmodel): Model header seen for the texture buffer its textures are in.
- [ob_layout struct ObMatrix](../include/ob_layout.md#struct-obmatrix): A 4x4 float matrix with translation in the last row.
- [ob_layout struct ObMatrixAlignment](../include/ob_layout.md#struct-obmatrixalignment): Instance view used to copy posed bone matrices to part matrices.
- [ob_layout struct Pose](../include/ob_layout.md#struct-pose): Position and rotation of one bone.
- [ob_layout struct Rig](../include/ob_layout.md#struct-rig): Skeleton slot seen for its pose buffer while a new instance is posed.
- [ob_layout struct Animation](../include/ob_layout.md#struct-animation): Loaded animation seen for its bone count.
- [ob_layout struct ThEntry](../include/ob_layout.md#struct-thentry): Chunk descriptor seen for its vertex range while vertices are moved into bone space.
- [ob_layout struct ThGeom](../include/ob_layout.md#struct-thgeom): Geometry set seen for positions, matrix bind bytes and normals.
- [ob_layout struct ThPart](../include/ob_layout.md#struct-thpart): Model part record seen for both chunk lists and geometry sets.
- [ob_layout struct ObLineOwner](../include/ob_layout.md#struct-oblineowner): Prop fields a line test needs to bring the line into model space.
- [ob_layout struct ObLineInst](../include/ob_layout.md#struct-oblineinst): Instance fields used to test a line against a model's collision polygons.

## include/pad.h

Page: [include/pad](../include/pad.md)

- [include/pad struct Plug](../include/pad.md#struct-plug): Connection point of a map tile: which tile pad it is and which doors it belongs to.

## include/pad_layout.h

Page: [pad_layout](../include/pad_layout.md)

- [pad_layout struct PadGameParms](../include/pad_layout.md#struct-padgameparms): View of the match parameters giving the game mode.
- [pad_layout struct PadPlayer](../include/pad_layout.md#struct-padplayer): View of the current player's position and view direction.
- [pad_layout struct PadPreload](../include/pad_layout.md#struct-padpreload): Preloaded file entry giving a pad file's data.
- [pad_layout struct PadTile](../include/pad_layout.md#struct-padtile): Placement of one tile whose pads are added to the level.
- [pad_layout struct PiWindow](../include/pad_layout.md#struct-piwindow): Pad module view of the drawing window.

## include/particle_layout.h

Page: [particle_layout](../include/particle_layout.md)

- [particle_layout struct ParticleList](../include/particle_layout.md#struct-particlelist): List-and-control view of a particle pool slot, giving the flags, spawn origin, emit rate, view mask, start delay and next link that the handle functions and list walkers use. Hazard: A pointer stays meaningful only until the slot is freed; the slot is then reused for any group type. particleFree clears the registered owner handle, so holders without one MUST drop their pointer themselves.
- [particle_layout struct ParticleExp](../include/particle_layout.md#struct-particleexp): Damage-tick view of an explosion group, naming the words that particleExplosionTick forwards to explosionDamage. Hazard: The names do not describe the contents. In particular the field called radius is the group age.
- [particle_layout struct PRGroup](../include/particle_layout.md#struct-prgroup): Initialisation view of one 6048-byte particle pool slot, used to build the free list when the particle system restarts.
- [particle_layout struct PRTex](../include/particle_layout.md#struct-prtex): Entry of the particletextures table seen as a name and a texture number, for resolving the textures at restart.
- [particle_layout struct PRTexName](../include/particle_layout.md#struct-prtexname): View of the record returned by preloadGetTexName, exposing only the word holding the loaded texture number. Hazard: particleRestart does not check the returned pointer for null.
- [particle_layout struct PFree](../include/particle_layout.md#struct-pfree): View of a pool slot used to release it: the type, owner handle address, child link and list links. Hazard: owner is the address of a handle variable held by another system. That variable MUST stay valid while the group lives, or the holder MUST clear owner (slot word 5, as bullet.c does) first.
- [particle_layout struct PGet](../include/particle_layout.md#struct-pget): View of a pool slot used by getgroup to take it off the free list, chain it on a per-type used list and attach its child slots.
- [particle_layout struct PGroup](../include/particle_layout.md#struct-pgroup): Common header of a particle group followed by a position and a direction, as used by the ray and tracer groups.
- [particle_layout struct Spark](../include/particle_layout.md#struct-spark): A burst of up to 50 spark streaks flying ballistically from one point, used for both impact sparks and gun sparks.
- [particle_layout struct SpriteSpark](../include/particle_layout.md#struct-spritespark): A burst of up to 30 sprite sparks flying ballistically from one point, coloured by a pulse type.
- [particle_layout struct ExplosionGroup](../include/particle_layout.md#struct-explosiongroup): An explosion: a cluster of expanding sprites with staggered start times, plus the data needed to apply blast damage and light. Bug: particleGetClosestExplosion sums all EXPLOSION_PARTICLES entries of scale, but only count of them are initialised. In split screen count is scaled down, so the rest are stale bytes from the slot's earlier use and can change the reported light. Hazard: target is a raw pointer into the caller's data and is not tracked if that data goes away.
- [particle_layout struct Smoke](../include/particle_layout.md#struct-smoke): A small puff of rotating, rising smoke sprites at one point.
- [particle_layout struct Pulse](../include/particle_layout.md#struct-pulse): A moving energy pulse drawn as a line of 20 rotating sprites along its direction of travel.
- [particle_layout struct ParticleInfo](../include/particle_layout.md#struct-particleinfo): Static parameters of one kind of burst, stream, trail or manual particle effect: texture, blend mode, timing, colour, size and motion.
- [particle_layout struct BurstGroup](../include/particle_layout.md#struct-burstgroup): Up to 100 particles thrown from one point at once, either following straight paths or falling and bouncing on a floor.
- [particle_layout struct GlassGroup](../include/particle_layout.md#struct-glassgroup): One pool slot of a shattering pane: the first holds the header and 80 shard matrices, its three child slots hold vertex, texture coordinate and motion data. Hazard: The code follows next three times without a null check, so a head MUST have its full child chain.
- [particle_layout struct TrailGroup](../include/particle_layout.md#struct-trailgroup): A moving emitter that leaves up to 100 particles along its path, such as a smoke or debris trail.
- [particle_layout struct BurstInfo](../include/particle_layout.md#struct-burstinfo): Second view of a particleinfos entry naming the words burst physics needs: gravity, floor friction and bounce.
- [particle_layout struct StreamGroup](../include/particle_layout.md#struct-streamgroup): A continuous emitter whose particles occupy a 100-entry ring buffer, such as a fountain or jet.
- [particle_layout struct TickGroup](../include/particle_layout.md#struct-tickgroup): Whole-slot view of a particle group used by the per-frame update and draw loops to age, cull and dispatch every type.
- [particle_layout struct ParticleTex](../include/particle_layout.md#struct-particletex): Entry of the particletextures table: a particle texture's name, pixel size and loaded texture number.
- [particle_layout struct PTypeInfo](../include/particle_layout.md#struct-ptypeinfo): Allocation and expiry rules for one of the 16 particle pool types.
- [particle_layout struct ExplosionDef](../include/particle_layout.md#struct-explosiondef): Colour and size of one kind of explosion.
- [particle_layout struct GlassData](../include/particle_layout.md#struct-glassdata): Per-shard colour and motion state of a shattering pane, stored in the third child slot of the glass group.
- [particle_layout struct GlassQuads](../include/particle_layout.md#struct-glassquads): Four 4-float vertices for each of 80 glass shards.
- [particle_layout struct ManualGroup](../include/particle_layout.md#struct-manualgroup): A group of up to 100 sprites whose positions, colours, spins and transform are set by the owning effect rather than simulated.
- [particle_layout struct GlassTexSlot](../include/particle_layout.md#struct-glasstexslot): A 40-byte entry of the current texture buffer, of which the glass renderer uses the DMA packet that selects the texture.
- [particle_layout struct ParticlePlayer](../include/particle_layout.md#struct-particleplayer): The particle code's view of the current player record: player index, field of view and camera matrices.

## include/player_layout.h

Page: [player_layout](../include/player_layout.md)

- [player_layout struct PlayerChallengeSetup](../include/player_layout.md#struct-playerchallengesetup): View of the active challenge definition exposing the character, start pad and start gun it forces on players.
- [player_layout struct PlayerStartGunChr](../include/player_layout.md#struct-playerstartgunchr): View of a character record exposing the selected gun combo and the owned combo slots set at spawn.
- [player_layout struct PlayerStartGunProp](../include/player_layout.md#struct-playerstartgunprop): Player prop seen by the start gun code, which only needs its character record.
- [player_layout struct PlayerStartGun](../include/player_layout.md#struct-playerstartgun): Player record view through which playerSetStartGun finds the player's prop.
- [player_layout struct PlayerSignon](../include/player_layout.md#struct-playersignon): View of one sign on profile entry in signonarray, used to read the player's chosen character.
- [player_layout struct StartChr](../include/player_layout.md#struct-startchr): View of a character record with the pad it stands nearest and its spawn effect, as used when a player is placed.
- [player_layout struct StartProp](../include/player_layout.md#struct-startprop): View of a player prop with the position, heading and previous position that placement resets.
- [player_layout struct StartPlayer](../include/player_layout.md#struct-startplayer): View of a player record with everything playerSetStartPos resets when a player is put on a start pad. Hazard: On builds other than US 1.1 the words from byte 1792 hold the hit effect values here but the death camera state in ViewPlayer.
- [player_layout struct PscControls](../include/player_layout.md#struct-psccontrols): A player's complete button mapping as one copyable block.
- [player_layout struct PscConfig](../include/player_layout.md#struct-pscconfig): Control settings at the start of a player's profile settings block: preset number, option bits and custom mapping.
- [player_layout struct PscPlayer](../include/player_layout.md#struct-pscplayer): Player record view holding the profile settings pointer and the live button mapping.
- [player_layout struct PlayerPos](../include/player_layout.md#struct-playerpos): View of a player record used when allocating the players and after forcibly repositioning them.
- [player_layout struct RestartPlayer](../include/player_layout.md#struct-restartplayer): Full layout of a player record as playerRestart initialises it for a level start.
- [player_layout struct RestartProp](../include/player_layout.md#struct-restartprop): View of a prop as created for a player at restart: ids, flags, model instance, position and links to character and player.
- [player_layout struct RestartDef](../include/player_layout.md#struct-restartdef): View of a character definition exposing the body sizes and speed copied to a player at restart.
- [player_layout struct PlayerClearChr](../include/player_layout.md#struct-playerclearchr): View of a character record with the selected combo and the loaded ammunition of both hands, cleared when a player's guns are removed.
- [player_layout struct PlayerClearProp](../include/player_layout.md#struct-playerclearprop): Player prop seen by playerClearGuns, used to reach the character record.
- [player_layout struct PlayerClear](../include/player_layout.md#struct-playerclear): View of a player record with the gun props and gun state of both hands.
- [player_layout struct PrChrDef](../include/player_layout.md#struct-prchrdef): Character definition view used by respawn to restore the eye drop of the character.
- [player_layout struct PrOb](../include/player_layout.md#struct-prob): View of a model instance with the two positions and velocity that respawn resets.
- [player_layout struct PrProp](../include/player_layout.md#struct-prprop): View of a player prop with the flags, model instance and height touched by respawn.
- [player_layout struct PrChr](../include/player_layout.md#struct-prchr): View of a character record with the definition number and a timer that respawn resets.
- [player_layout struct PrTarget](../include/player_layout.md#struct-prtarget): Auto aim record of one character, seen by respawn which only drops its visibility.
- [player_layout struct PrPlayer](../include/player_layout.md#struct-prplayer): View of a player record with the values playerRespawn restores after a death.
- [player_layout struct PrHud](../include/player_layout.md#struct-prhud): HUD entry view with the damage flash and message timer that respawn clears.
- [player_layout struct PlayerDieChr](../include/player_layout.md#struct-playerdiechr): View of a character record with the identity, killer and death bookkeeping used when a player dies.
- [player_layout struct PlayerDieProp](../include/player_layout.md#struct-playerdieprop): View of a prop taking part in a player death, either the victim or whatever killed it.
- [player_layout struct PlayerDie](../include/player_layout.md#struct-playerdie): Player record view driven by playerDie and playerOnGroundDie.
- [player_layout struct PlayerHud](../include/player_layout.md#struct-playerhud): One player's HUD entry holding the on screen message and how long it remains.
- [player_layout struct AaModel](../include/player_layout.md#struct-aamodel): View of a model definition giving the joint that auto aim targets.
- [player_layout struct AaObj](../include/player_layout.md#struct-aaobj): View of a model instance with its joint matrices and model, used to locate the aim point.
- [player_layout struct AaPChr](../include/player_layout.md#struct-aapchr): Character record of an aiming player's prop, seen only for its team.
- [player_layout struct AaProp](../include/player_layout.md#struct-aaprop): View of a prop as auto aim and the death camera need it: flags, instance, position, heading and character.
- [player_layout struct AaTarget](../include/player_layout.md#struct-aatarget): Auto aim result for one character as seen by one player.
- [player_layout struct AaPlayer](../include/player_layout.md#struct-aaplayer): View of a player record as the auto aim test uses it: eye position, view direction, room and result buffer.
- [player_layout struct AaChr](../include/player_layout.md#struct-aachr): View of a character record with the fields auto aim tests and updates.
- [player_layout struct AaHit](../include/player_layout.md#struct-aahit): Head of a line test hit, read to tell what blocked the auto aim ray.
- [player_layout struct AaCur](../include/player_layout.md#struct-aacur): Current player view used to check whether that player is dead during auto aim.
- [player_layout struct ViewChr](../include/player_layout.md#struct-viewchr): View of a character record used by the death camera to choose something to look at.
- [player_layout struct ViewActor](../include/player_layout.md#struct-viewactor): Character record of the dead player, seen for the prop the death camera follows.
- [player_layout struct ViewPlayer](../include/player_layout.md#struct-viewplayer): View of a player record as the death camera drives it: eye drop, position, view direction and scan state. Hazard: The bytes from 1792 are shared with other views, including hit effect fields reset on placement.
- [player_layout struct TestProp](../include/player_layout.md#struct-testprop): View of a player prop's animation heading words, used by the testanims debug routine and animation calls.
- [player_layout struct TestPlayer](../include/player_layout.md#struct-testplayer): Player record view used by the testanims debug routine to step through animations.
- [player_layout struct ChrMotion](../include/player_layout.md#struct-chrmotion): View of a character record with the values the movement animation selector blends and reads.
- [player_layout struct PropMotion](../include/player_layout.md#struct-propmotion): View of a player prop with the animation instance and the headings the animation selector sets.
- [player_layout struct AnimPlayer](../include/player_layout.md#struct-animplayer): Player record view from which playerselectanim picks the movement animation.
- [player_layout struct DbgChr](../include/player_layout.md#struct-dbgchr): Prop flags view used by the debug hit test to toggle one flag.
- [player_layout struct DbgPlayer](../include/player_layout.md#struct-dbgplayer): View spanning the first two player records, used by the debugtesthits routine to test a shot from player 0 to player 1. Hazard: tx, ty, tz and target lie past the 1820 byte record, in the second player's entry. With one local player they are outside the allocation.
- [player_layout struct PlayerWin](../include/player_layout.md#struct-playerwin): Start of a player record: player number and screen rectangle.
- [player_layout struct StartRef](../include/player_layout.md#struct-startref): One story mode start position entry: creation filter and pad number.
- [player_layout struct StartLevel](../include/player_layout.md#struct-startlevel): View of a level setup exposing its list of player start references.
- [player_layout struct StartPad](../include/player_layout.md#struct-startpad): Level pad as a player start: position and heading.
- [player_layout struct RestartParms](../include/player_layout.md#struct-restartparms): Byte level view of the match setup used to assign characters and teams at restart.
- [player_layout struct RestartHud](../include/player_layout.md#struct-restarthud): View of a HUD entry used to zero the damage flash and message timer at restart.

## include/preload_layout.h

Page: [preload_layout](../include/preload_layout.md)

- [preload_layout struct Preload](../include/preload_layout.md#struct-preload): One queued file, object or texture load for the level preload pass. Bug: preloadAddFile sorts its entry by sector without ever setting it, and preloadReset does not clear sector, so plain files are ordered by a leftover value. Hazard: The preloadAdd functions do not check for more than 500 entries.

## include/printf_layout.h

Page: [printf_layout](../include/printf_layout.md)

- [printf_layout struct PrintfFILE](../include/printf_layout.md#struct-printffile): The printf front end's view of a stdio stream, exposing only its owning reentrancy pointer.

## include/prop_layout.h

Page: [prop_layout](../include/prop_layout.md)

- [prop_layout struct PropHandler](../include/prop_layout.md#struct-prophandler): One callback slot of a prop: a generic callback, a damage callback and a data argument. Hazard: propSetHandler does not clear damage, so a reused prop slot keeps the previous prop's damage callback until the level restarts.
- [prop_layout struct PropDef](../include/prop_layout.md#struct-propdef): Static description of one prop id: its kind, model and behaviour flags.
- [prop_layout struct DoorData](../include/prop_layout.md#struct-doordata): Run time state of one door prop: how it moves and how far it is open. Hazard: leveldoors is 608 bytes (room for 15 records) and numdoors is not bounds checked.
- [prop_layout struct DestructibleData](../include/prop_layout.md#struct-destructibledata): View of a character record used by propKill to reach its armour word.
- [prop_layout struct GunData](../include/prop_layout.md#struct-gundata): View of the gun prop linked to an auto gun or deer gun, used to change its flags.
- [prop_layout struct PropGeometryRecord](../include/prop_layout.md#struct-propgeometryrecord): One record of a model part's vertex run list, as used to size override buffers.
- [prop_layout struct PropPart](../include/prop_layout.md#struct-proppart): One 80 byte part record of a prop model: its vertex lists, part flags and pivot data.
- [prop_layout struct PropObModel](../include/prop_layout.md#struct-propobmodel): Header of a loaded prop model: how many parts, matrices and lights it has.
- [prop_layout struct PropObDefinition](../include/prop_layout.md#struct-propobdefinition): View of the prop that owns an object instance, used to read its flags for lighting.
- [prop_layout struct ObInstance](../include/prop_layout.md#struct-obinstance): A prop's own instance of a model: matrices, lighting and per instance overrides. Hazard: mtx and lightData point into per frame memory and MUST NOT be kept across frames.
- [prop_layout struct PropChr](../include/prop_layout.md#struct-propchr): Two field view used to read a character's number, or an owning prop's room.
- [prop_layout struct Prop](../include/prop_layout.md#struct-prop): One object in the level: door, character, pickup, vehicle, turret, projectile head, corpse or scenery. Hazard: propNew does not check num_props against max_props. A reused slot is not cleared, so members propNew does not set keep old values.
- [prop_layout struct PropHead](../include/prop_layout.md#struct-prophead): Raw 112 byte storage slot for a flying head's state. Hazard: getfreehead returns null when all slots are busy, and headPropNew writes through the result unchecked.
- [prop_layout struct BagState](../include/prop_layout.md#struct-bagstate): View of a bag pickup's data used to decide who may carry it.
- [prop_layout struct BagHolder](../include/prop_layout.md#struct-bagholder): View of a bag prop that exposes its pickup data pointer.
- [prop_layout struct BagChr](../include/prop_layout.md#struct-bagchr): View of a character record with the members that matter for bag pickup and messages.
- [prop_layout struct PickupPreloadTexture](../include/prop_layout.md#struct-pickuppreloadtexture): View of a preloaded texture record that yields its texture number.
- [prop_layout struct AimPlayer](../include/prop_layout.md#struct-aimplayer): View of a 1820 byte player record with the members prop aiming, use and lighting code reads.
- [prop_layout struct PropWallData](../include/prop_layout.md#struct-propwalldata): One vertical collision wall of a prop: a segment with bottom and top heights.
- [prop_layout struct PropObAnim](../include/prop_layout.md#struct-propobanim): View of a character's object instance with its animation members.
- [prop_layout struct ChrData](../include/prop_layout.md#struct-chrdata): View of a character record with the state and effect members prop code reads.
- [prop_layout struct CentreRecord](../include/prop_layout.md#struct-centrerecord): One vertex run of a model part as used to compute model bounds.
- [prop_layout struct CentreVerts](../include/prop_layout.md#struct-centreverts): Vertex array header of one stream of a model part.
- [prop_layout struct CentrePart](../include/prop_layout.md#struct-centrepart): Bounds code's view of an 80 byte model part record.
- [prop_layout struct PropRemoteSlot](../include/prop_layout.md#struct-propremoteslot): 140 byte storage slot for one remote turret's state. Hazard: Each allocation holds 25 records and numremotes is not bounds checked.
- [prop_layout struct PropPartTypes](../include/prop_layout.md#struct-propparttypes): View of a skeleton block that maps model parts to body part types.
- [prop_layout struct RTLink](../include/prop_layout.md#struct-rtlink): Companion record of a remote turret identifying who fires through it.
- [prop_layout struct DoorVolume](../include/prop_layout.md#struct-doorvolume): Level volume record giving the placement of a door.
- [prop_layout struct LobsterData](../include/prop_layout.md#struct-lobsterdata): Animation angles of the lobster pickup, stored in the tail of its pickup record.
- [prop_layout struct LobsterPart](../include/prop_layout.md#struct-lobsterpart): Lobster code's view of the first model part, exposing its pivot points.
- [prop_layout struct PickupData](../include/prop_layout.md#struct-pickupdata): Tick code's view of a pickup's data: what it gives, where it belongs and how it behaves.
- [prop_layout struct PickupChr](../include/prop_layout.md#struct-pickupchr): Pickup code's view of a 4624 byte character record: inventory, team and position prop.
- [prop_layout struct PickupTickPad](../include/prop_layout.md#struct-pickuptickpad): View of a level pad used to release its occupied mark.
- [prop_layout struct PickupGun](../include/prop_layout.md#struct-pickupgun): View of a 400 byte weapon definition used to test its flags on pickup.
- [prop_layout struct PickupCombo](../include/prop_layout.md#struct-pickupcombo): View of a weapon combination entry that yields its display name.
- [prop_layout struct PickupPlayer](../include/prop_layout.md#struct-pickupplayer): Opaque 1820 byte player record used only as the players array stride.
- [prop_layout struct PickupEscort](../include/prop_layout.md#struct-pickupescort): Escort objective entry naming the prop being escorted.
- [prop_layout struct DropChr](../include/prop_layout.md#struct-dropchr): Character record view used to score a delivered or returned bag.
- [prop_layout struct DropBag](../include/prop_layout.md#struct-dropbag): View of a bag pickup record with its team and home placement.
- [prop_layout struct HeadSourceData](../include/prop_layout.md#struct-headsourcedata): View of a character record with what is needed to knock its head off.
- [prop_layout struct HeadSkeleton](../include/prop_layout.md#struct-headskeleton): View of a skeleton block that yields its matrix data.
- [prop_layout struct HeadSourceOb](../include/prop_layout.md#struct-headsourceob): View of the object instance of the character losing its head.
- [prop_layout struct HeadData](../include/prop_layout.md#struct-headdata): Creation side view of a flying head's state. Hazard: The slot pointer can be null when all 15 slots are in use, and headPropNew does not check it.
- [prop_layout struct RTPlayer](../include/prop_layout.md#struct-rtplayer): Player record view used when a player takes over a remote turret.
- [prop_layout struct RTChr](../include/prop_layout.md#struct-rtchr): Character record view with the weapon, aim and turret members used by remote turrets.
- [prop_layout struct RTPad](../include/prop_layout.md#struct-rtpad): View of a player's preferences used to test whether turret recoil may rumble.
- [prop_layout struct RTPlayerSlot](../include/prop_layout.md#struct-rtplayerslot): View of a player record with its preferences and character prop.
- [prop_layout struct RTFront](../include/prop_layout.md#struct-rtfront): View of the front end state that exposes the pause flag.
- [prop_layout struct ChrTickGun](../include/prop_layout.md#struct-chrtickgun): View of a 400 byte weapon definition used to pick character animations.
- [prop_layout struct ChrTickTeam](../include/prop_layout.md#struct-chrtickteam): View of the record a character points to for its glow team.
- [prop_layout struct ChrAfterSkeleton](../include/prop_layout.md#struct-chrafterskeleton): Skeleton block view listing the matrices used for attachments and effects.
- [prop_layout struct ChrAfterOb](../include/prop_layout.md#struct-chrafterob): View of a character's object instance with matrices, skeleton and animation state.
- [prop_layout struct PickupDropData](../include/prop_layout.md#struct-pickupdropdata): View of a pickup record while it flies to a pad after being dropped.
- [prop_layout struct DropPad](../include/prop_layout.md#struct-droppad): View of a level pad used to release it when a dropped bag is delivered.
- [prop_layout struct PdChr](../include/prop_layout.md#struct-pdchr): Character record view with the inventory and pad members used when dropping a carried item.
- [prop_layout struct PdGun](../include/prop_layout.md#struct-pdgun): View of a 400 byte weapon definition that yields its ammunition type.
- [prop_layout struct PdPad](../include/prop_layout.md#struct-pdpad): View of a level pad with its occupied flag and position.
- [prop_layout struct PdData](../include/prop_layout.md#struct-pddata): View of a pickup record as propDrop sets up its flight.
- [prop_layout struct PropTickOb](../include/prop_layout.md#struct-proptickob): View of an object instance used to allocate its per frame buffers. Hazard: The buffers belong to the display frame and MUST NOT be freed or retained.
- [prop_layout struct AttachPart](../include/prop_layout.md#struct-attachpart): View of the first model part of an attached item, exposing its pivot.
- [prop_layout struct AttachProp](../include/prop_layout.md#struct-attachprop): View of a prop that exposes the saved position of a held item.
- [prop_layout struct PdChallengeMod](../include/prop_layout.md#struct-pdchallengemod): Per character damage modifiers of a challenge.
- [prop_layout struct PdChallengeSetup](../include/prop_layout.md#struct-pdchallengesetup): View of a challenge definition that reaches its damage modifier table.
- [prop_layout struct PdChrDef](../include/prop_layout.md#struct-pdchrdef): Character definition view used for its voice sounds.
- [prop_layout struct PdHud](../include/prop_layout.md#struct-pdhud): View of a 352 byte HUD record that receives the damage flash.
- [prop_layout struct PropOverride](../include/prop_layout.md#struct-propoverride): Table entry of replacement vertex buffers for one stream of one model part. Hazard: levelgfxpointers holds 200 entries and numgfxpointers is not bounds checked.
- [prop_layout struct WallMem](../include/prop_layout.md#struct-wallmem): Header of one block of the prop wall and floor bump allocator. Hazard: propAllocWallMem returns null for requests over 4096 bytes.
- [prop_layout struct PropOrigBounds](../include/prop_layout.md#struct-proporigbounds): Model space collision template of one prop id: its walls and floors and the model matrix each follows. Bug: For type 4 (door) props only the first four wallParts entries and the first floorParts entry are written, once per part, although there are four walls and one floor per part.
- [prop_layout struct PropFloor](../include/prop_layout.md#struct-propfloor): One walkable polygon carried by a prop, with a variable number of corners. Hazard: vertices is a zero length array; sizeof covers only the header.
- [prop_layout struct RTRemote](../include/prop_layout.md#struct-rtremote): State of a remote turret: aiming limits, target, operator and recoil. Bug: While sweeping, the height used to place the aim point adds the pivot's x offset to the turret height where the y offset would be expected.
- [prop_layout struct DropTeamNames](../include/prop_layout.md#struct-dropteamnames): US 1.1 table of the four team name strings used in bag messages.
- [prop_layout struct DropTeamText](../include/prop_layout.md#struct-dropteamtext): Table of the four team name string indices used in bag messages outside US 1.1.
- [prop_layout struct HeadMtx](../include/prop_layout.md#struct-headmtx): A 16 word matrix slot viewed as floats, integers or pointers.
- [prop_layout struct HeadTickData](../include/prop_layout.md#struct-headtickdata): Per frame state of a flying head. Bug: On a bounce the speed is computed as sqrtf(x squared) plus y squared plus z squared, with the square root around only the first term.
- [prop_layout struct DropPadProp](../include/prop_layout.md#struct-droppadprop): Pairing of a pad number with the delivery prop found there.
- [prop_layout struct PropWindow](../include/prop_layout.md#struct-propwindow): Screen rectangle layout declared for prop code.
- [prop_layout struct PdTeam](../include/prop_layout.md#struct-pdteam): Team table entry giving a team's name and colour.
- [prop_layout struct PickupPad](../include/prop_layout.md#struct-pickuppad): View of a level pad that yields its position for spawning a pickup.
- [prop_layout struct NewPickupData](../include/prop_layout.md#struct-newpickupdata): Full 120 byte pickup record created for every pickup prop.
- [prop_layout struct CorpseMtx](../include/prop_layout.md#struct-corpsemtx): A 4 by 4 float matrix wrapped so it can be copied by assignment.
- [prop_layout struct CorpseOb](../include/prop_layout.md#struct-corpseob): View of an object instance with the pose and limb state a corpse inherits.
- [prop_layout struct CorpseData](../include/prop_layout.md#struct-corpsedata): Type data of a corpse prop: its pool slot and the aim pose at death.
- [prop_layout struct PropPickupData](../include/prop_layout.md#struct-proppickupdata): View of a pickup record used to make a collected pickup reappear.
- [prop_layout struct AnimOb](../include/prop_layout.md#struct-animob): View of an object instance with its world and per viewport matrix arrays.
- [prop_layout struct PlayerMtxHolder](../include/prop_layout.md#struct-playermtxholder): View of a player record that yields its view matrix.
- [prop_layout struct AimDirectionRef](../include/prop_layout.md#struct-aimdirectionref): View of a character record that yields its aim direction.

## include/propsetup_layout.h

Page: [propsetup_layout](../include/propsetup_layout.md)

- [propsetup_layout struct PropsetupProp](../include/propsetup_layout.md#struct-propsetupprop): View of a prop as the in game prop placement editor handles it: ids, flags, position, heading and data record.
- [propsetup_layout struct PropData](../include/propsetup_layout.md#struct-propdata): View of a character record with its two attached props and the direction used for the editor's aim ray.
- [propsetup_layout struct PropType](../include/propsetup_layout.md#struct-proptype): One entry of the prop definition table, exposing only the prop type.
- [propsetup_layout struct PropsetupPlayer](../include/propsetup_layout.md#struct-propsetupplayer): View of the current player as the prop editor sees it: position, prop, room and the result of the last aim test.

## include/ps2regs.h

Page: [ps2regs](../include/ps2regs.md)

- [ps2regs enum Ps2Address](../include/ps2regs.md#enum-ps2address): Physical addresses of the Emotion Engine hardware registers and scratchpad that the code accesses directly. Hazard: Register accesses MUST be volatile and of the width the register expects. Scratchpad contents are shared by all users and do not survive another user's writes.

## include/refill_layout.h

Page: [refill_layout](../include/refill_layout.md)

- [refill_layout struct RefillReent](../include/refill_layout.md#struct-refillreent): View of the newlib reentrancy structure exposing whether standard I/O has been initialised.
- [refill_layout struct refillFILE](../include/refill_layout.md#struct-refillfile): The newlib stdio stream structure as __srefill uses it to refill the read buffer.

## include/roomlight_layout.h

Page: [roomlight_layout](../include/roomlight_layout.md)

- [roomlight_layout struct RoomProp](../include/roomlight_layout.md#struct-roomprop): Lighting view of the prop that draws a room.
- [roomlight_layout struct LightBuffer](../include/roomlight_layout.md#struct-lightbuffer): 48-byte per part record of an instance's override table.
- [roomlight_layout struct RoomLightSet](../include/roomlight_layout.md#struct-roomlightset): Object instance view used to retint a room's vertex colours.
- [roomlight_layout struct RoomLight](../include/roomlight_layout.md#struct-roomlight): Live animated light of one room.
- [roomlight_layout struct RoomLightInitial](../include/roomlight_layout.md#struct-roomlightinitial): Starting light settings of one room of a tile level.
- [roomlight_layout struct Override](../include/roomlight_layout.md#struct-override): One 24-byte half of a part's lighting override record.
- [roomlight_layout struct LightPart](../include/roomlight_layout.md#struct-lightpart): 80-byte model part record as room lighting reads it.
- [roomlight_layout struct RoomLightData](../include/roomlight_layout.md#struct-roomlightdata): Instance view used to attach the override table at level start.

## include/sdr_main.h

Page: [sdr_main](../include/sdr_main.md)

- [sdr_main struct sd_transfer](../include/sdr_main.md#struct-sd_transfer): SIF DMA descriptor for copying sound data from the EE to IOP memory. Hazard: source is only borrowed; with wait other than 1 it MUST stay valid until the DMA finishes.

## include/signon.h

Page: [include/signon](../include/signon.md)

- [include/signon struct SignonInfo](../include/signon.md#struct-signoninfo): Where one player profile of the main list is stored: its memory card slot and save file id.

## include/signon_layout.h

Page: [signon_layout](../include/signon_layout.md)

- [signon_layout struct SignonGameParms](../include/signon_layout.md#struct-signongameparms): Sign on code's view of the global current game parameters, used to test the game flags.
- [signon_layout struct StatsRow](../include/signon_layout.md#struct-statsrow): One 36 byte per level record of a stats block, as nine untyped words.
- [signon_layout struct NewStats](../include/signon_layout.md#struct-newstats): Layout of a whole 2804 byte stats block as statsNew clears it.
- [signon_layout struct PlayerPrefs](../include/signon_layout.md#struct-playerprefs): A player's saved control, character and game preferences.
- [signon_layout struct Signon](../include/signon_layout.md#struct-signon): One player profile: name, preferences, settings word and statistics, 2936 bytes as stored in save files. Hazard: signonNew copies the name with strcpy, so a name MUST fit in 32 bytes including the terminator.
- [signon_layout struct signonGVDisp](../include/signon_layout.md#struct-signongvdisp): One entry of a menu variable's choice list, mapping a value to its text.
- [signon_layout struct StatsChallenge](../include/signon_layout.md#struct-statschallenge): A profile's record for one challenge: how often it was won and the best score.
- [signon_layout struct StatsLevel](../include/signon_layout.md#struct-statslevel): A profile's record for one level: play counts, total time and best completion times.
- [signon_layout struct StatsData](../include/signon_layout.md#struct-statsdata): The leading 1616 bytes of a stats block: character, level and challenge records.

## include/sound_layout.h

Page: [sound_layout](../include/sound_layout.md)

- [sound_layout struct SoundPreloadFile](../include/sound_layout.md#struct-soundpreloadfile): View of a preload table entry giving the loaded data and size of a sound file.
- [sound_layout struct SoundEntry](../include/sound_layout.md#struct-soundentry): One entry of the static sound table as playback uses it: file, envelope, pitch, volume, flags and where the sample is in sound memory.
- [sound_layout struct SoundPlayer](../include/sound_layout.md#struct-soundplayer): View of a player record with the eye position and view matrix used to attenuate and pan sounds.
- [sound_layout struct SoundSlot](../include/sound_layout.md#struct-soundslot): The sound table entry as the delayed sound streaming code uses it, with the sample address held as a pointer.

## include/soundtool.h

Page: [include/soundtool](../include/soundtool.md)

- [include/soundtool struct SoundDef](../include/soundtool.md#struct-sounddef): Definition of one game sound, edited by the sound tool and saved back as source text.

## include/soundtool_layout.h

Page: [soundtool_layout](../include/soundtool_layout.md)

- [soundtool_layout struct SoundtoolFrontState](../include/soundtool_layout.md#struct-soundtoolfrontstate): The sound tool's view of the current front end state: navigation bits, repeat amount and page depth.
- [soundtool_layout struct SoundtoolMenu](../include/soundtool_layout.md#struct-soundtoolmenu): Header of a sound tool menu: item count and layout origin, followed in memory by the items.
- [soundtool_layout struct SoundtoolMenuItem](../include/soundtool_layout.md#struct-soundtoolmenuitem): One sound tool menu item: label, position, focus id, behaviour flags, linked data and navigation neighbours.
- [soundtool_layout struct SoundtoolFrontBox](../include/soundtool_layout.md#struct-soundtoolfrontbox): A laid out clickable box of a sound tool page: screen rectangle, id and draw callback.
- [soundtool_layout struct SoundtoolPageInfo](../include/soundtool_layout.md#struct-soundtoolpageinfo): One open sound tool page: its definition, focused box and the boxes built this frame.
- [soundtool_layout struct SoundtoolPageDef](../include/soundtool_layout.md#struct-soundtoolpagedef): Static definition of a sound tool page: callbacks and the item focused when it opens.
- [soundtool_layout struct DispVal](../include/soundtool_layout.md#struct-dispval): Value label list of a sound tool variable, laid out as two value and string index pairs.
- [soundtool_layout struct SoundtoolGvVal](../include/soundtool_layout.md#struct-soundtoolgvval): An editable value of the sound tool menu, such as the volume.
- [soundtool_layout struct SoundtoolZoomBox](../include/soundtool_layout.md#struct-soundtoolzoombox): The sound tool's view of an animated zoom box used by its message popup.
- [soundtool_layout struct StWindow](../include/soundtool_layout.md#struct-stwindow): View of the active screen window used to place sound tool drawing.
- [soundtool_layout struct SndToolState](../include/soundtool_layout.md#struct-sndtoolstate): The sound tool's current selection: sound number and its envelope values.

## include/special_layout.h

Page: [special_layout](../include/special_layout.md)

- [special_layout struct SpecialObModel](../include/special_layout.md#struct-specialobmodel): Model header view used by the animated scenery props: part count and texture slot.
- [special_layout struct SpecialOb](../include/special_layout.md#struct-specialob): View of a scenery prop's object instance: model and matrix array.
- [special_layout struct SpecialProp](../include/special_layout.md#struct-specialprop): View of a prop used as animated or interactive level scenery, dispatched on its id.
- [special_layout struct WaterGroup](../include/special_layout.md#struct-watergroup): One vertex range record of a water part, used to size the wave weight array.
- [special_layout struct WaterPart](../include/special_layout.md#struct-waterpart): 80-byte model part of a water surface as read by the wave weight precomputation.
- [special_layout struct WaterPreloadTexture](../include/special_layout.md#struct-waterpreloadtexture): View of a preloaded texture entry giving its texture number for the water animation frames.
- [special_layout struct SpecialModelPart](../include/special_layout.md#struct-specialmodelpart): 80-byte scenery model part giving the source vertex streams that are deformed each frame.
- [special_layout struct SwingData](../include/special_layout.md#struct-swingdata): Pendulum state of a swinging prop inside its data block.
- [special_layout struct Spaceship1Part](../include/special_layout.md#struct-spaceship1part): View of a model part giving the second vertex stream of the first spaceship.
- [special_layout struct HologramChr](../include/special_layout.md#struct-hologramchr): Character record viewed for its state and prop, used for proximity tests by scenery.
- [special_layout struct LiftData](../include/special_layout.md#struct-liftdata): State of the lift prop inside its data block.
- [special_layout struct PlanetSpawnData](../include/special_layout.md#struct-planetspawndata): Colour gradient and vertical scale of the planet spawn effect inside its data block.
- [special_layout struct WaterParameters](../include/special_layout.md#struct-waterparameters): One wave parameter for each of the three water props.
- [special_layout struct WaterTextureInfo](../include/special_layout.md#struct-watertextureinfo): One frame of the animated water texture.
- [special_layout struct SwingVector](../include/special_layout.md#struct-swingvector): A three float vector used for swing axes and rotation angles of impact handling.

## include/specialfx_layout.h

Page: [specialfx_layout](../include/specialfx_layout.md)

- [specialfx_layout struct SpecialFxProp](../include/specialfx_layout.md#struct-specialfxprop): View of a prop created or faded by the spawn and special effects.
- [specialfx_layout struct SpecialFxTexture](../include/specialfx_layout.md#struct-specialfxtexture): View of a preloaded texture entry giving the texture number of an effect texture.
- [specialfx_layout struct FxManual](../include/specialfx_layout.md#struct-fxmanual): View of a manual particle system: its particle count, transform and per-particle arrays.
- [specialfx_layout struct SpecialFxGroup](../include/specialfx_layout.md#struct-specialfxgroup): One running special effect: its kind, anchor points, age, random value and the props and particle systems it owns.
- [specialfx_layout struct SpawnFxGroup](../include/specialfx_layout.md#struct-spawnfxgroup): One spawn or respawn transition: the prop being faded, its timer and colour. Hazard: The completion branch of spawnfxTick reads prop->child without testing prop for null.
- [specialfx_layout struct SpecialFxVector](../include/specialfx_layout.md#struct-specialfxvector): A world position or direction passed to the spawn space tests.
- [specialfx_layout struct FxTag](../include/specialfx_layout.md#struct-fxtag): DMA tag appended to the display list by the effect quad renderer.
- [specialfx_layout struct FxTexture](../include/specialfx_layout.md#struct-fxtexture): One 40-byte texture entry of the current texture buffer, holding its selection packet.
- [specialfx_layout struct FxBuffer](../include/specialfx_layout.md#struct-fxbuffer): View of the current texture buffer that reaches its texture entry table.
- [specialfx_layout struct SpecialFxPlayer](../include/specialfx_layout.md#struct-specialfxplayer): View of the current player record giving the camera data used by effect drawing.
- [specialfx_layout struct SpawnChr](../include/specialfx_layout.md#struct-spawnchr): View of a character record passed to specialfxNewSpawn.
- [specialfx_layout struct SpecialfxGameParms](../include/specialfx_layout.md#struct-specialfxgameparms): View of the game parameters with the game type and option flags used by spawn effects.

## include/sprintf_layout.h

Page: [sprintf_layout](../include/sprintf_layout.md)

- [sprintf_layout struct SprintfFILE](../include/sprintf_layout.md#struct-sprintffile): A temporary string output stream that lets sprintf drive vfprintf into a caller's buffer. Hazard: No length limit is applied (w and size are 0x7fffffff), so the destination MUST be large enough for the whole result.

## include/sscanf_layout.h

Page: [sscanf_layout](../include/sscanf_layout.md)

- [sscanf_layout struct SscanfFILE](../include/sscanf_layout.md#struct-sscanffile): Temporary read-only stream over a string, built by sscanf for __svfscanf.

## include/starfield_layout.h

Page: [starfield_layout](../include/starfield_layout.md)

- [starfield_layout struct StarTexture](../include/starfield_layout.md#struct-startexture): Texture preload entry layout exposing a texture number at offset 20.
- [starfield_layout struct Fire](../include/starfield_layout.md#struct-fire): One of the fifty space fire particles of level 17, as six floats with the last word also read as a colour.
- [starfield_layout struct StarPlayer](../include/starfield_layout.md#struct-starplayer): Player record seen for the field of view and camera matrices used to draw particles.
- [starfield_layout struct Star](../include/starfield_layout.md#struct-star): A moving star particle of the level 17 sky, reused by each of the three star volumes with its own mapping to position.
- [starfield_layout struct StarWindow](../include/starfield_layout.md#struct-starwindow): The global screen window as particle projection reads it.
- [starfield_layout struct StarOrigin](../include/starfield_layout.md#struct-starorigin): Centre point of one of the three star volumes.

## include/stats.h

Page: [include/stats](../include/stats.md)

- [include/stats struct PlayerStats](../include/stats.md#struct-playerstats): Statistics of one character for the current match: numbered totals, per weapon and per opponent tables, and kill streak tracking. Bug: statsCalcMedals averages stat 46 by adding every value to the already computed average before dividing by the participant count, so that average is too high for the scores that use it.

## include/stats_layout.h

Page: [stats_layout](../include/stats_layout.md)

- [stats_layout struct StatsGameParms](../include/stats_layout.md#struct-statsgameparms): The fields of the global game settings that statistics depend on.
- [stats_layout struct StatsLifeStats](../include/stats_layout.md#struct-statslifestats): Career statistics of a profile for one play category, accumulated match by match and saved with the profile.
- [stats_layout struct StatsChrInfo](../include/stats_layout.md#struct-statschrinfo): Per character record seen only for the team number.

## include/texbuf.h

Page: [texbuf](../include/texbuf.md)

- [texbuf struct TexBufEntry](../include/texbuf.md#struct-texbufentry): One loaded texture record of a texture buffer, seen for the DMA data that selects it.
- [texbuf struct TexBuf](../include/texbuf.md#struct-texbuf): View of the current texture buffer that reaches its texture records.

## include/text.h

Page: [include/text](../include/text.md)

- [include/text struct CapsInfo](../include/text.md#struct-capsinfo): Accent glyph drawn over an accented letter.

## include/text_layout.h

Page: [text_layout](../include/text_layout.md)

- [text_layout struct TexInfo](../include/text_layout.md#struct-texinfo): View of a preload entry exposing a texture number.
- [text_layout struct TextTexBufEntry](../include/text_layout.md#struct-texttexbufentry): One 40-byte texture buffer slot, of which the text code reads the dimensions.
- [text_layout struct TextTexBuf](../include/text_layout.md#struct-texttexbuf): View of the current texture buffer that exposes its slot table.
- [text_layout struct textFont](../include/text_layout.md#struct-textfont): One font of the text system: glyph table, kerning data, line metrics and texture.

## include/textbox.h

Page: [include/textbox](../include/textbox.md)

- [include/textbox struct StringEdit](../include/textbox.md#struct-stringedit): State of one on-screen keyboard: placement, key cursor, the buffer being edited and the result.

## include/textbox_layout.h

Page: [textbox_layout](../include/textbox_layout.md)

- [textbox_layout struct TextboxFrontState](../include/textbox_layout.md#struct-textboxfrontstate): View of the current front end state exposing its input flags to the on-screen keyboard.
- [textbox_layout struct EditFont](../include/textbox_layout.md#struct-editfont): View of the current font giving its height for text layout.
- [textbox_layout struct textboxWindow2](../include/textbox_layout.md#struct-textboxwindow2): View of the global window used to position the on-screen keyboard.

## include/thread.h

Page: [thread](../include/thread.md)

- [thread struct thread_status](../include/thread.md#struct-thread_status): Kernel thread status block, seen only for the thread priority.

## include/timers_layout.h

Page: [timers_layout](../include/timers_layout.md)

- [timers_layout struct TimerBytes](../include/timers_layout.md#struct-timerbytes): A 24 byte block the size of a timer record, used to copy a whole record at once.

## include/ungetc_layout.h

Page: [ungetc_layout](../include/ungetc_layout.md)

- [ungetc_layout struct UngetcReent](../include/ungetc_layout.md#struct-ungetcreent): Newlib reentrancy structure seen for the stdio initialised flag.
- [ungetc_layout struct ungetcFILE](../include/ungetc_layout.md#struct-ungetcfile): Newlib stdio stream record as used to push characters back onto an input stream.

## include/unlock_layout.h

Page: [unlock_layout](../include/unlock_layout.md)

- [unlock_layout struct ChallengeStat](../include/unlock_layout.md#struct-challengestat): A pair of words in the saved challenge table as the unlock rules see it, starting at a best score.
- [unlock_layout struct SaveData](../include/unlock_layout.md#struct-savedata): View of a saved stats block giving story best times per level and the challenge scores.
- [unlock_layout struct UnlockDef](../include/unlock_layout.md#struct-unlockdef): One unlock rule: what kind of progress is tested and with which values.
- [unlock_layout struct UnlockSet](../include/unlock_layout.md#struct-unlockset): A counted list of unlock rules that must all be met.
- [unlock_layout struct UnlockStoryEntry](../include/unlock_layout.md#struct-unlockstoryentry): One story mission as the unlock test reads the story table, mainly for its level number.

## include/vfprintf_layout.h

Page: [vfprintf_layout](../include/vfprintf_layout.md)

- [vfprintf_layout struct VfprintfFILE](../include/vfprintf_layout.md#struct-vfprintffile): The leading members of a C library stream as the formatted output code uses them. Hazard: The temporary stream sets only the members __sbprintf needs; its read pointer and the words past write are left uninitialised.
- [vfprintf_layout struct VfprintfReent](../include/vfprintf_layout.md#struct-vfprintfreent): View of the reentrancy structure that shows whether stdio has been initialised.

## include/vsprintf_layout.h

Page: [vsprintf_layout](../include/vsprintf_layout.md)

- [vsprintf_layout struct VsprintfFILE](../include/vsprintf_layout.md#struct-vsprintffile): Stack stream that makes vfprintf write into a caller's string. Hazard: No output bound is applied (space is 0x7fffffff), so the destination MUST be large enough.

## include/weather_layout.h

Page: [weather_layout](../include/weather_layout.md)

- [weather_layout struct Weather](../include/weather_layout.md#struct-weather): State of the level weather, which supplies the wind used by particle and prop effects; its members differ between US 1.1 and the other builds. Bug: In US 1.1 weatherCalcWindStrengthInDir ignores the position and direction and returns the z component of the current wind.

## include/wsetup_layout.h

Page: [wsetup_layout](../include/wsetup_layout.md)

- [wsetup_layout struct WsetupReent](../include/wsetup_layout.md#struct-wsetupreent): View of the newlib reentrancy record that exposes the stdio initialised flag.
- [wsetup_layout struct wsetupFILE](../include/wsetup_layout.md#struct-wsetupfile): View of the newlib stdio stream object as used to prepare a stream for writing.

## include/zbtest_layout.h

Page: [zbtest_layout](../include/zbtest_layout.md)

- [zbtest_layout struct TorchProp](../include/zbtest_layout.md#struct-torchprop): View of the shared torch prop whose instance is repositioned and drawn once per queued torch. Hazard: Nothing in the sources or listed assembly assigns torchprop, so torchGfx would dereference null; no caller of zbtestDrawTorch was found to queue a torch.
- [zbtest_layout struct ZBPoint](../include/zbtest_layout.md#struct-zbpoint): One depth test sample of a glow: the screen depth buffer position to read, the expected depth and its weight.
- [zbtest_layout struct Glow](../include/zbtest_layout.md#struct-glow): One queued screen space glow sprite for the current frame.
- [zbtest_layout struct FlareFx](../include/zbtest_layout.md#struct-flarefx): One queued lens flare for the current frame.
- [zbtest_layout struct Torch](../include/zbtest_layout.md#struct-torch): One queued torch given by two world points.
- [zbtest_layout struct ImagePacket](../include/zbtest_layout.md#struct-imagepacket): DMA packet that makes the GS send a frame or depth buffer rectangle back to memory. Hazard: The buffer is read by DMA after FlushCache, so it MUST NOT be reused before the transfer ends.
- [zbtest_layout struct FlareData](../include/zbtest_layout.md#struct-flaredata): Static description of one lens flare type as a chain of up to ten textured sprites.
- [zbtest_layout struct GlowTexInfo](../include/zbtest_layout.md#struct-glowtexinfo): View of a texture table entry giving the size of the glow texture.
- [zbtest_layout struct GlowTexBuffer](../include/zbtest_layout.md#struct-glowtexbuffer): View of the current texture buffer exposing its table of texture entries.

## include/zoombox_layout.h

Page: [zoombox_layout](../include/zoombox_layout.md)

- [zoombox_layout struct Rect](../include/zoombox_layout.md#struct-rect): A screen rectangle given by its two corners.
- [zoombox_layout struct ZoomboxState](../include/zoombox_layout.md#struct-zoomboxstate): One animated menu frame that grows from its centre to a target rectangle.
- [zoombox_layout struct ZoomboxTexName](../include/zoombox_layout.md#struct-zoomboxtexname): View of a preloaded texture entry giving its texture number.
