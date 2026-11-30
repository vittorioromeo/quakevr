// map_dm4.cpp -- the game code of QuakeC's waypoints/map_dm4.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int map_dm4 = 9651;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// waypoints/map_dm4.qc:9
void map_dm4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::map_dm4, 5);
	// make_way('776.0 -808.0 -210.0', '33 34 47', 0, 2);
	QSETV(OFS_PARM0, glm::vec3(776.0f, -808.0f, -210.0f));
	QSETV(OFS_PARM1, glm::vec3(33.0f, 34.0f, 47.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 2.0f;
	QCPP_CALL(441939, 4, qct::make_way);
	// make_way('272.0 -952.0  46.0', '18 17 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(272.0f, -952.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(18.0f, 17.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441944, 4, qct::make_way);
	// make_way('112.0 -1136.0 -82.0', '57 16 8', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(112.0f, -1136.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(57.0f, 16.0f, 8.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441949, 4, qct::make_way);
	// make_way('784.0 -176.0  46.0', '22 0 28', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(784.0f, -176.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(22.0f, 0.0f, 28.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441954, 4, qct::make_way);
	// make_way('-64.0 -232.0 -50.0', '24 27 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-64.0f, -232.0f, -50.0f));
	QSETV(OFS_PARM1, glm::vec3(24.0f, 27.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441959, 4, qct::make_way);
	// make_way('-64.0 512.0 -274.0', '46 59 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-64.0f, 512.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(46.0f, 59.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441964, 4, qct::make_way);
	// make_way('428.0 -966.0 -82.0', '57 9 8', 58, 0);
	QSETV(OFS_PARM0, glm::vec3(428.0f, -966.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(57.0f, 9.0f, 8.0f));
	F(OFS_PARM2) = 58.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441969, 4, qct::make_way);
	// make_way('134.0 -820.0 -82.0', '3 57 58', 7, 0);
	QSETV(OFS_PARM0, glm::vec3(134.0f, -820.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(3.0f, 57.0f, 58.0f));
	F(OFS_PARM2) = 7.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441974, 4, qct::make_way);
	// make_way('426.0 -790.0 -82.0', '58 57 7', 3, 0);
	QSETV(OFS_PARM0, glm::vec3(426.0f, -790.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(58.0f, 57.0f, 7.0f));
	F(OFS_PARM2) = 3.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441979, 4, qct::make_way);
	// make_way('336.0 -732.0 -82.0', '58 54 0', 11, 0);
	QSETV(OFS_PARM0, glm::vec3(336.0f, -732.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(58.0f, 54.0f, 0.0f));
	F(OFS_PARM2) = 11.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441984, 4, qct::make_way);
	// make_way('354.0 -471.0 -86.0', '55 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(354.0f, -471.0f, -86.0f));
	QSETV(OFS_PARM1, glm::vec3(55.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441989, 4, qct::make_way);
	// make_way('188.0 -408.0 -82.0', '54 11 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(188.0f, -408.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(54.0f, 11.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441994, 4, qct::make_way);
	// make_way('505.0 -318.0 -82.0', '54 15 14', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(505.0f, -318.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(54.0f, 15.0f, 14.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(441999, 4, qct::make_way);
	// make_way('512.0 -97.0 -82.0', '13 15 53', 35, 0);
	QSETV(OFS_PARM0, glm::vec3(512.0f, -97.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(13.0f, 15.0f, 53.0f));
	F(OFS_PARM2) = 35.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442004, 4, qct::make_way);
	// make_way('631.0 -386.0 -82.0', '13 14 35', 0, 4);
	QSETV(OFS_PARM0, glm::vec3(631.0f, -386.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(13.0f, 14.0f, 35.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 4.0f;
	QCPP_CALL(442009, 4, qct::make_way);
	// make_way('337.0 -1206.0  -2.0', '3 17 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(337.0f, -1206.0f, -2.0f));
	QSETV(OFS_PARM1, glm::vec3(3.0f, 17.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442014, 4, qct::make_way);
	// make_way('334.0 -1016.0  46.0', '16 18 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(334.0f, -1016.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(16.0f, 18.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442019, 4, qct::make_way);
	// make_way('337.0 -863.0  42.0', '17 19 43', 0, 4);
	QSETV(OFS_PARM0, glm::vec3(337.0f, -863.0f, 42.0f));
	QSETV(OFS_PARM1, glm::vec3(17.0f, 19.0f, 43.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 4.0f;
	QCPP_CALL(442024, 4, qct::make_way);
	// make_way('337.0 -737.0  46.0', '18 20 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(337.0f, -737.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(18.0f, 20.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442029, 4, qct::make_way);
	// make_way('337.0 -508.0  46.0', '19 21 23', 13, 0);
	QSETV(OFS_PARM0, glm::vec3(337.0f, -508.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(19.0f, 21.0f, 23.0f));
	F(OFS_PARM2) = 13.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442034, 4, qct::make_way);
	// make_way('516.0 -468.0  46.0', '20 54 13', 22, 0);
	QSETV(OFS_PARM0, glm::vec3(516.0f, -468.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(20.0f, 54.0f, 13.0f));
	F(OFS_PARM2) = 22.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442039, 4, qct::make_way);
	// make_way('610.0 -180.0  46.0', '21 4 51', 14, 0);
	QSETV(OFS_PARM0, glm::vec3(610.0f, -180.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(21.0f, 4.0f, 51.0f));
	F(OFS_PARM2) = 14.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442044, 4, qct::make_way);
	// make_way('120.0 -478.0  46.0', '20 24 54', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(120.0f, -478.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(20.0f, 24.0f, 54.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442049, 4, qct::make_way);
	// make_way('143.0 -303.0 -34.0', '23 25 5', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(143.0f, -303.0f, -34.0f));
	QSETV(OFS_PARM1, glm::vec3(23.0f, 25.0f, 5.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442054, 4, qct::make_way);
	// make_way('160.0 -183.0 -50.0', '24 52 0', 0, 384);
	QSETV(OFS_PARM0, glm::vec3(160.0f, -183.0f, -50.0f));
	QSETV(OFS_PARM1, glm::vec3(24.0f, 52.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 384.0f;
	QCPP_CALL(442059, 4, qct::make_way);
	// make_way('199.0  76.0 -82.0', '52 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(199.0f, 76.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(52.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442064, 4, qct::make_way);
	// make_way('-120.0 -518.0 -50.0', '5 28 56', 0, 2);
	QSETV(OFS_PARM0, glm::vec3(-120.0f, -518.0f, -50.0f));
	QSETV(OFS_PARM1, glm::vec3(5.0f, 28.0f, 56.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 2.0f;
	QCPP_CALL(442069, 4, qct::make_way);
	// make_way('868.0 -176.0  46.0', '48 4 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(868.0f, -176.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(48.0f, 4.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442074, 4, qct::make_way);
	// make_way('847.0 -578.0  46.0', '48 30 31', 1, 0);
	QSETV(OFS_PARM0, glm::vec3(847.0f, -578.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(48.0f, 30.0f, 31.0f));
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442079, 4, qct::make_way);
	// make_way('1121.0 -593.0  46.0', '29 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(1121.0f, -593.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(29.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442084, 4, qct::make_way);
	// make_way('983.0 -457.0 -82.0', '32 33 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(983.0f, -457.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(32.0f, 33.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442089, 4, qct::make_way);
	// make_way('993.0 -594.0 -82.0', '31 33 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(993.0f, -594.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(31.0f, 33.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442094, 4, qct::make_way);
	// make_way('772.0 -471.0 -82.0', '32 31 1', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(772.0f, -471.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(32.0f, 31.0f, 1.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442099, 4, qct::make_way);
	// make_way('368.0 -92.0 -274.0', '35 44 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(368.0f, -92.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(35.0f, 44.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442104, 4, qct::make_way);
	// make_way('375.0 -239.0 -274.0', '34 41 36', 0, 128);
	QSETV(OFS_PARM0, glm::vec3(375.0f, -239.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(34.0f, 41.0f, 36.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 128.0f;
	QCPP_CALL(442109, 4, qct::make_way);
	// make_way('-49.0 -234.0 -274.0', '35 37 42', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-49.0f, -234.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(35.0f, 37.0f, 42.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442114, 4, qct::make_way);
	// make_way('-56.0  75.0 -274.0', '36 38 46', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-56.0f, 75.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(36.0f, 38.0f, 46.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442119, 4, qct::make_way);
	// make_way(' 69.0  70.0 -274.0', '37 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(69.0f, 70.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(37.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442124, 4, qct::make_way);
	// make_way('620.0 -242.0 -274.0', '41 40 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(620.0f, -242.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(41.0f, 40.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442129, 4, qct::make_way);
	// make_way('624.0 -42.0 -274.0', '39 45 49', 43, 0);
	QSETV(OFS_PARM0, glm::vec3(624.0f, -42.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(39.0f, 45.0f, 49.0f));
	F(OFS_PARM2) = 43.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442134, 4, qct::make_way);
	// make_way('514.0 -240.0 -274.0', '35 39 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(514.0f, -240.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(35.0f, 39.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442139, 4, qct::make_way);
	// make_way('206.0 -245.0 -274.0', '14 0 0', 0, 4096);
	QSETV(OFS_PARM0, glm::vec3(206.0f, -245.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(14.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 4096.0f;
	QCPP_CALL(442144, 4, qct::make_way);
	// make_way('626.0  58.0 -274.0', '49 18 45', 0, 2);
	QSETV(OFS_PARM0, glm::vec3(626.0f, 58.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(49.0f, 18.0f, 45.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 2.0f;
	QCPP_CALL(442149, 4, qct::make_way);
	// make_way('369.0  65.0 -266.0', '34 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(369.0f, 65.0f, -266.0f));
	QSETV(OFS_PARM1, glm::vec3(34.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442154, 4, qct::make_way);
	// make_way('701.0  66.0 -274.0', '40 49 43', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(701.0f, 66.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(40.0f, 49.0f, 43.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442159, 4, qct::make_way);
	// make_way('-60.0 334.0 -274.0', '37 6 0', 0, 128);
	QSETV(OFS_PARM0, glm::vec3(-60.0f, 334.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(37.0f, 6.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 128.0f;
	QCPP_CALL(442164, 4, qct::make_way);
	// make_way('752.0 -502.0 -82.0', '48 0 0', 0, 4096);
	QSETV(OFS_PARM0, glm::vec3(752.0f, -502.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(48.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 4096.0f;
	QCPP_CALL(442169, 4, qct::make_way);
	// make_way('856.0 -391.0  46.0', '28 29 33', 31, 0);
	QSETV(OFS_PARM0, glm::vec3(856.0f, -391.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(28.0f, 29.0f, 33.0f));
	F(OFS_PARM2) = 31.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442174, 4, qct::make_way);
	// make_way('553.0  66.0 -274.0', '43 45 40', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(553.0f, 66.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(43.0f, 45.0f, 40.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442179, 4, qct::make_way);
	// make_way('557.0 -45.0  46.0', '51 14 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(557.0f, -45.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(51.0f, 14.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442184, 4, qct::make_way);
	// make_way('605.0 -113.0  46.0', '22 50 0', 0, 4096);
	QSETV(OFS_PARM0, glm::vec3(605.0f, -113.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(22.0f, 50.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 4096.0f;
	QCPP_CALL(442189, 4, qct::make_way);
	// make_way('173.0 -60.0 -82.0', '25 26 0', 0, 384);
	QSETV(OFS_PARM0, glm::vec3(173.0f, -60.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(25.0f, 26.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 384.0f;
	QCPP_CALL(442194, 4, qct::make_way);
	// make_way('224.0 -59.0 -82.0', '26 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(224.0f, -59.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(26.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442199, 4, qct::make_way);
	// make_way('335.0 -431.0 -82.0', '35 13 12', 10, 0);
	QSETV(OFS_PARM0, glm::vec3(335.0f, -431.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(35.0f, 13.0f, 12.0f));
	F(OFS_PARM2) = 10.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442204, 4, qct::make_way);
	// make_way('434.0 -390.0 -82.0', '22 0 0', 0, 4096);
	QSETV(OFS_PARM0, glm::vec3(434.0f, -390.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(22.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 4096.0f;
	QCPP_CALL(442209, 4, qct::make_way);
	// make_way('-183.0 -472.0 -50.0', '27 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-183.0f, -472.0f, -50.0f));
	QSETV(OFS_PARM1, glm::vec3(27.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442214, 4, qct::make_way);
	// make_way('314.0 -1027.0 -82.0', '58 3 7', 9, 0);
	QSETV(OFS_PARM0, glm::vec3(314.0f, -1027.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(58.0f, 3.0f, 7.0f));
	F(OFS_PARM2) = 9.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442219, 4, qct::make_way);
	// make_way('336.0 -801.0 -82.0', '10 9 8', 57, 0);
	QSETV(OFS_PARM0, glm::vec3(336.0f, -801.0f, -82.0f));
	QSETV(OFS_PARM1, glm::vec3(10.0f, 9.0f, 8.0f));
	F(OFS_PARM2) = 57.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442224, 4, qct::make_way);
	// make_way('-61.0 573.0 -274.0', '6 0 0', 0, 0);
	QSETV(OFS_PARM0, glm::vec3(-61.0f, 573.0f, -274.0f));
	QSETV(OFS_PARM1, glm::vec3(6.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(442229, 4, qct::make_way);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void map_dm4 ()
{
	float *const qg = qcvm->globals;
	qc::map_dm4 ();
	QCPP_DONEG();
}
} // namespace qct
