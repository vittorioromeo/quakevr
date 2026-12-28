// map_dm3.cpp -- the game code of QuakeC's waypoints/map_dm3.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int map_dm3 = 9650;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// waypoints/map_dm3.qc:9
void map_dm3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::map_dm3);
	qc::make_way (glm::vec3 (-888.799988f, -71.0f, 6.0f), glm::vec3 (44.0f, 3.0f, 2.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-937.400024f, 19.2000008f, 6.0f), glm::vec3 (3.0f, 1.0f, 45.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-827.200012f, 26.1000004f, 6.0f), glm::vec3 (1.0f, 2.0f, 4.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-801.5f, 366.799988f, 6.0f), glm::vec3 (3.0f, 5.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-783.799988f, 774.200012f, 6.0f), glm::vec3 (4.0f, 6.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-550.200012f, 759.599976f, 6.0f), glm::vec3 (5.0f, 7.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-574.0f, 368.0f, 6.0f), glm::vec3 (6.0f, 8.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-430.200012f, 378.299988f, 6.0f), glm::vec3 (7.0f, 9.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-406.899994f, 784.0f, 6.0f), glm::vec3 (8.0f, 10.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-259.899994f, 772.299988f, 6.0f), glm::vec3 (9.0f, 11.0f, 12.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-243.699997f, 250.5f, 14.0f), glm::vec3 (10.0f, 12.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-35.7999992f, 581.599976f, 62.0f), glm::vec3 (10.0f, 11.0f, 13.0f), 14.0f, 0.0f);
	qc::make_way (glm::vec3 (29.5f, 647.5f, 62.0f), glm::vec3 (12.0f, 15.0f, 49.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (521.900024f, 603.400024f, 78.0f), glm::vec3 (12.0f, 15.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (507.600006f, 514.299988f, 78.0f), glm::vec3 (14.0f, 13.0f, 16.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (504.299988f, 308.399994f, 78.0f), glm::vec3 (15.0f, 20.0f, 17.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (175.199997f, -34.7000008f, 78.0f), glm::vec3 (16.0f, 19.0f, 20.0f), 18.0f, 0.0f);
	qc::make_way (glm::vec3 (485.799988f, -387.200012f, 78.0f), glm::vec3 (17.0f, 21.0f, 19.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (368.0f, -201.699997f, 78.0f), glm::vec3 (17.0f, 18.0f, 51.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (397.0f, 124.900002f, 78.0f), glm::vec3 (16.0f, 17.0f, 51.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (496.0f, -558.099976f, 78.0f), glm::vec3 (18.0f, 22.0f, 58.0f), 31.0f, 0.0f);
	qc::make_way (glm::vec3 (147.5f, -528.0f, 174.0f), glm::vec3 (21.0f, 23.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-213.300003f, -528.0f, 174.0f), glm::vec3 (22.0f, 24.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-229.600006f, -865.0f, 174.0f), glm::vec3 (23.0f, 25.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (339.0f, -873.599976f, 286.0f), glm::vec3 (24.0f, 26.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (341.200012f, -538.200012f, 286.0f), glm::vec3 (25.0f, 27.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-143.0f, -535.0f, 350.0f), glm::vec3 (26.0f, 28.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-143.300003f, -696.599976f, 350.0f), glm::vec3 (27.0f, 29.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (283.600006f, -703.700012f, 350.0f), glm::vec3 (28.0f, 30.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (371.0f, -699.799988f, 286.0f), glm::vec3 (31.0f, 0.0f, 0.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (416.0f, -691.299988f, 6.0f), glm::vec3 (33.0f, 32.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (253.899994f, -794.900024f, 6.0f), glm::vec3 (31.0f, 57.0f, 34.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (253.699997f, -610.400024f, 6.0f), glm::vec3 (57.0f, 31.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-64.0f, -727.5f, 6.0f), glm::vec3 (32.0f, 35.0f, 36.0f), 37.0f, 0.0f);
	qc::make_way (glm::vec3 (-40.5999985f, -874.299988f, 6.0f), glm::vec3 (34.0f, 37.0f, 58.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (43.7000008f, -535.099976f, 6.0f), glm::vec3 (37.0f, 57.0f, 34.0f), 56.0f, 0.0f);
	qc::make_way (glm::vec3 (-172.100006f, -560.900024f, 6.0f), glm::vec3 (38.0f, 36.0f, 35.0f), 34.0f, 0.0f);
	qc::make_way (glm::vec3 (-298.600006f, -563.700012f, 6.0f), glm::vec3 (39.0f, 37.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-318.600006f, -710.5f, 6.0f), glm::vec3 (38.0f, 40.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-629.400024f, -683.200012f, 6.0f), glm::vec3 (39.0f, 41.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-626.900024f, -449.0f, 6.0f), glm::vec3 (40.0f, 42.0f, 43.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-565.700012f, -449.0f, 6.0f), glm::vec3 (41.0f, 19.0f, 0.0f), 0.0f, 2.0f);
	qc::make_way (glm::vec3 (-654.900024f, -271.100006f, 6.0f), glm::vec3 (41.0f, 44.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-873.299988f, -247.0f, 6.0f), glm::vec3 (43.0f, 1.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-939.900024f, 347.700012f, 142.0f), glm::vec3 (46.0f, 2.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-912.700012f, 821.5f, 142.0f), glm::vec3 (47.0f, 45.0f, 5.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-577.0f, 859.700012f, 142.0f), glm::vec3 (50.0f, 46.0f, 48.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-556.0f, 784.599976f, 142.0f), glm::vec3 (47.0f, 6.0f, 59.0f), 0.0f, 256.0f);
	qc::make_way (glm::vec3 (-98.5f, 799.299988f, 142.0f), glm::vec3 (13.0f, 50.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-198.800003f, 861.0f, 142.0f), glm::vec3 (49.0f, 47.0f, 10.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (584.5f, -30.1000004f, -146.0f), glm::vec3 (52.0f, 69.0f, 71.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (288.5f, -27.3999996f, -154.0f), glm::vec3 (53.0f, 51.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (126.699997f, -188.800003f, -154.0f), glm::vec3 (54.0f, 52.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-164.399994f, -210.300003f, -154.0f), glm::vec3 (55.0f, 53.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (-177.899994f, -425.600006f, -90.0f), glm::vec3 (56.0f, 54.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (52.5999985f, -443.0f, -10.0f), glm::vec3 (36.0f, 55.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (71.4000015f, -634.099976f, 6.0f), glm::vec3 (36.0f, 33.0f, 32.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (496.0f, -880.0f, 78.0f), glm::vec3 (35.0f, 21.0f, 31.0f), 0.0f, 128.0f);
	qc::make_way (glm::vec3 (-528.0f, 664.400024f, 142.0f), glm::vec3 (60.0f, 6.0f, 0.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (-496.799988f, 461.0f, 142.0f), glm::vec3 (59.0f, 8.0f, 7.0f), 61.0f, 65792.0f);
	qc::make_way (glm::vec3 (-466.899994f, 320.200012f, 142.0f), glm::vec3 (62.0f, 11.0f, 7.0f), 60.0f, 65824.0f);
	qc::make_way (glm::vec3 (-459.700012f, 277.200012f, 166.0f), glm::vec3 (63.0f, 0.0f, 0.0f), 0.0f, 65824.0f);
	qc::make_way (glm::vec3 (-467.299988f, 208.0f, 198.0f), glm::vec3 (11.0f, 64.0f, 0.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (-719.900024f, 208.0f, 206.0f), glm::vec3 (63.0f, 68.0f, 0.0f), 0.0f, 65664.0f);
	qc::make_way (glm::vec3 (-825.0f, 251.199997f, 206.0f), glm::vec3 (68.0f, 66.0f, 3.0f), 0.0f, 65792.0f);
	qc::make_way (glm::vec3 (-799.700012f, 108.199997f, 206.0f), glm::vec3 (67.0f, 2.0f, 0.0f), 0.0f, 65568.0f);
	qc::make_way (glm::vec3 (-688.0f, 99.5999985f, 206.0f), glm::vec3 (66.0f, 0.0f, 0.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (-797.700012f, 318.5f, 206.0f), glm::vec3 (65.0f, 64.0f, 45.0f), 0.0f, 65664.0f);
	qc::make_way (glm::vec3 (822.799988f, -265.399994f, -162.0f), glm::vec3 (51.0f, 70.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1000.0f, -29.8999996f, -162.0f), glm::vec3 (71.0f, 69.0f, 122.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (827.200012f, 198.100006f, -162.0f), glm::vec3 (51.0f, 70.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1970.0f, -31.5f, -146.0f), glm::vec3 (123.0f, 78.0f, 73.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1982.59998f, 197.300003f, -66.0f), glm::vec3 (72.0f, 74.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1964.09998f, 437.299988f, -66.0f), glm::vec3 (73.0f, 75.0f, 76.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1544.80005f, 491.799988f, -66.0f), glm::vec3 (74.0f, 76.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1693.0f, 400.0f, -66.0f), glm::vec3 (75.0f, 74.0f, 77.0f), 0.0f, 256.0f);
	qc::make_way (glm::vec3 (1695.40002f, 362.0f, -42.0f), glm::vec3 (132.0f, 131.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1963.09998f, -436.799988f, -2.0f), glm::vec3 (72.0f, 79.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1380.40002f, -427.399994f, -2.0f), glm::vec3 (78.0f, 102.0f, 80.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1186.5f, -681.200012f, -2.0f), glm::vec3 (81.0f, 79.0f, 121.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1322.40002f, -745.5f, -2.0f), glm::vec3 (82.0f, 80.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1461.80005f, -756.200012f, -2.0f), glm::vec3 (85.0f, 83.0f, 81.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1432.69995f, -944.0f, -2.0f), glm::vec3 (82.0f, 84.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1248.5f, -926.599976f, -2.0f), glm::vec3 (83.0f, 101.0f, 0.0f), 0.0f, 2.0f);
	qc::make_way (glm::vec3 (1707.90002f, -715.700012f, -2.0f), glm::vec3 (86.0f, 82.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1821.0f, -850.599976f, -2.0f), glm::vec3 (87.0f, 85.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1531.5f, -899.700012f, 110.0f), glm::vec3 (88.0f, 86.0f, 82.0f), 85.0f, 0.0f);
	qc::make_way (glm::vec3 (1125.5f, -896.200012f, 110.0f), glm::vec3 (89.0f, 87.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (986.5f, -799.599976f, 110.0f), glm::vec3 (90.0f, 88.0f, 80.0f), 121.0f, 0.0f);
	qc::make_way (glm::vec3 (811.099976f, -657.700012f, 110.0f), glm::vec3 (91.0f, 89.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (658.099976f, -638.400024f, 110.0f), glm::vec3 (92.0f, 90.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (656.0f, -356.399994f, 78.0f), glm::vec3 (93.0f, 91.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (824.900024f, -256.700012f, 78.0f), glm::vec3 (94.0f, 92.0f, 51.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (952.099976f, -32.7999992f, 78.0f), glm::vec3 (95.0f, 93.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (817.299988f, 175.899994f, 78.0f), glm::vec3 (96.0f, 94.0f, 51.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (633.200012f, 323.0f, 78.0f), glm::vec3 (97.0f, 95.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (631.700012f, 415.299988f, 78.0f), glm::vec3 (98.0f, 96.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (822.900024f, 444.200012f, 78.0f), glm::vec3 (99.0f, 101.0f, 97.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1111.5f, 624.0f, 78.0f), glm::vec3 (101.0f, 100.0f, 98.0f), 0.0f, 256.0f);
	qc::make_way (glm::vec3 (1114.59998f, 651.299988f, 102.0f), glm::vec3 (111.0f, 0.0f, 0.0f), 0.0f, 768.0f);
	qc::make_way (glm::vec3 (1338.19995f, 383.399994f, 78.0f), glm::vec3 (102.0f, 99.0f, 98.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1366.0f, -48.7999992f, -2.0f), glm::vec3 (79.0f, 101.0f, 123.0f), 122.0f, 0.0f);
	qc::make_way (glm::vec3 (1355.80005f, 65.9000015f, -370.0f), glm::vec3 (128.0f, 125.0f, 132.0f), 104.0f, 65600.0f);
	qc::make_way (glm::vec3 (1362.59998f, 635.0f, -334.0f), glm::vec3 (103.0f, 135.0f, 0.0f), 0.0f, 65792.0f);
	qc::make_way (glm::vec3 (1366.69995f, 875.599976f, -274.0f), glm::vec3 (135.0f, 111.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (841.799988f, 1105.19995f, -242.0f), glm::vec3 (111.0f, 112.0f, 107.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1439.69995f, 1113.69995f, -213.0f), glm::vec3 (106.0f, 108.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1871.40002f, 990.599976f, -191.0f), glm::vec3 (107.0f, 109.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1851.0f, 655.5f, -158.0f), glm::vec3 (108.0f, 110.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1542.30005f, 802.5f, -274.0f), glm::vec3 (105.0f, 104.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1074.90002f, 805.099976f, -274.0f), glm::vec3 (105.0f, 112.0f, 106.0f), 135.0f, 0.0f);
	qc::make_way (glm::vec3 (703.5f, 681.700012f, -242.0f), glm::vec3 (111.0f, 106.0f, 113.0f), 0.0f, 1024.0f);
	qc::make_way (glm::vec3 (608.0f, 681.200012f, -82.0f), glm::vec3 (114.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (612.400024f, 789.099976f, -82.0f), glm::vec3 (115.0f, 111.0f, 0.0f), 0.0f, 1024.0f);
	qc::make_way (glm::vec3 (614.099976f, 858.299988f, 46.0f), glm::vec3 (116.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (618.900024f, 1020.40002f, 46.0f), glm::vec3 (115.0f, 117.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (539.700012f, 1025.0f, 62.0f), glm::vec3 (116.0f, 118.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (516.599976f, 923.799988f, 62.0f), glm::vec3 (117.0f, 119.0f, 0.0f), 0.0f, 1024.0f);
	qc::make_way (glm::vec3 (511.399994f, 848.0f, 238.0f), glm::vec3 (120.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (504.799988f, 654.799988f, 238.0f), glm::vec3 (119.0f, 14.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1112.40002f, -706.799988f, -2.0f), glm::vec3 (89.0f, 80.0f, 0.0f), 0.0f, 4096.0f);
	qc::make_way (glm::vec3 (1124.40002f, -31.3999996f, -146.0f), glm::vec3 (138.0f, 70.0f, 124.0f), 126.0f, 0.0f);
	qc::make_way (glm::vec3 (1654.0f, -38.5999985f, -146.0f), glm::vec3 (137.0f, 72.0f, 131.0f), 129.0f, 0.0f);
	qc::make_way (glm::vec3 (1160.0f, 78.5f, -147.199997f), glm::vec3 (125.0f, 122.0f, 0.0f), 0.0f, 512.0f);
	qc::make_way (glm::vec3 (1137.30005f, 45.9000015f, -370.0f), glm::vec3 (124.0f, 103.0f, 127.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (1161.09998f, -144.399994f, -148.300003f), glm::vec3 (122.0f, 127.0f, 0.0f), 0.0f, 66048.0f);
	qc::make_way (glm::vec3 (1159.69995f, -167.300003f, -370.0f), glm::vec3 (126.0f, 125.0f, 128.0f), 134.0f, 65536.0f);
	qc::make_way (glm::vec3 (1468.40002f, -211.199997f, -370.0f), glm::vec3 (129.0f, 103.0f, 133.0f), 130.0f, 65536.0f);
	qc::make_way (glm::vec3 (1654.80005f, -127.0f, -162.199997f), glm::vec3 (123.0f, 128.0f, 134.0f), 0.0f, 65600.0f);
	qc::make_way (glm::vec3 (1798.0f, -355.0f, -370.0f), glm::vec3 (128.0f, 133.0f, 0.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (1660.19995f, 51.5f, -152.0f), glm::vec3 (132.0f, 123.0f, 0.0f), 0.0f, 64.0f);
	qc::make_way (glm::vec3 (1657.09998f, 71.4000015f, -370.0f), glm::vec3 (103.0f, 131.0f, 133.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (1621.59998f, -110.800003f, -370.0f), glm::vec3 (128.0f, 132.0f, 130.0f), 0.0f, 65536.0f);
	qc::make_way (glm::vec3 (1344.80005f, -141.699997f, -370.0f), glm::vec3 (127.0f, 103.0f, 128.0f), 129.0f, 65536.0f);
	qc::make_way (glm::vec3 (1368.69995f, 785.299988f, -271.100006f), glm::vec3 (105.0f, 104.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1365.59998f, -34.0999985f, -146.0f), glm::vec3 (138.0f, 137.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1536.19995f, -35.5999985f, -146.0f), glm::vec3 (136.0f, 123.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1197.90002f, -32.7999992f, -146.0f), glm::vec3 (122.0f, 136.0f, 0.0f), 0.0f, 0.0f);
	qc::make_way (glm::vec3 (1537.0f, 8.80000019f, -146.0f), glm::vec3 (123.0f, 102.0f, 0.0f), 0.0f, 4096.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
