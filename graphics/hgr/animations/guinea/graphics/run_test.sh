#!/bin/sh

echo "+ gpp003_gpp002.hgr"
../../../../../utils/binary-patch/vmw_diff gpp001_gpp002.hgr gpp003_gpp002.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp001_gpp002.hgr test.diff test.out > /dev/null
cmp gpp003_gpp002.hgr test.out

echo "+ gpp003_gpp004.hgr"
../../../../../utils/binary-patch/vmw_diff gpp003_gpp002.hgr gpp003_gpp004.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp003_gpp002.hgr test.diff test.out > /dev/null
cmp gpp003_gpp004.hgr test.out

echo "+ gpp005_gpp004.hgr"
../../../../../utils/binary-patch/vmw_diff gpp003_gpp004.hgr gpp005_gpp004.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp003_gpp004.hgr test.diff test.out > /dev/null
cmp gpp005_gpp004.hgr test.out

echo "+ gpp005_gpp006.hgr"
../../../../../utils/binary-patch/vmw_diff gpp005_gpp004.hgr gpp005_gpp006.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp005_gpp004.hgr test.diff test.out > /dev/null
cmp gpp005_gpp006.hgr test.out

echo "+ gpp007_gpp006.hgr"
../../../../../utils/binary-patch/vmw_diff gpp005_gpp006.hgr gpp007_gpp006.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp005_gpp006.hgr test.diff test.out > /dev/null
cmp gpp007_gpp006.hgr test.out

echo "+ gpp007_gpp008.hgr"
../../../../../utils/binary-patch/vmw_diff gpp007_gpp006.hgr gpp007_gpp008.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp007_gpp006.hgr test.diff test.out > /dev/null
cmp gpp007_gpp008.hgr test.out

echo "+ gpp009_gpp008.hgr"
../../../../../utils/binary-patch/vmw_diff gpp007_gpp008.hgr gpp009_gpp008.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp007_gpp008.hgr test.diff test.out > /dev/null
cmp gpp009_gpp008.hgr test.out

echo "+ gpp009_gpp010.hgr"
../../../../../utils/binary-patch/vmw_diff gpp009_gpp008.hgr gpp009_gpp010.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp009_gpp008.hgr test.diff test.out > /dev/null
cmp gpp009_gpp010.hgr test.out

echo "+ gpp011_gpp010.hgr"
../../../../../utils/binary-patch/vmw_diff gpp009_gpp010.hgr gpp011_gpp010.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp009_gpp010.hgr test.diff test.out > /dev/null
cmp gpp011_gpp010.hgr test.out

echo "+ gpp011_gpp012.hgr"
../../../../../utils/binary-patch/vmw_diff gpp011_gpp010.hgr gpp011_gpp012.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp011_gpp010.hgr test.diff test.out > /dev/null
cmp gpp011_gpp012.hgr test.out

echo "+ gpp013_gpp012.hgr"
../../../../../utils/binary-patch/vmw_diff gpp011_gpp012.hgr gpp013_gpp012.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp011_gpp012.hgr test.diff test.out > /dev/null
cmp gpp013_gpp012.hgr test.out

echo "+ gpp013_gpp014.hgr"
../../../../../utils/binary-patch/vmw_diff gpp013_gpp012.hgr gpp013_gpp014.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp013_gpp012.hgr test.diff test.out > /dev/null
cmp gpp013_gpp014.hgr test.out

echo "+ gpp015_gpp014.hgr"
../../../../../utils/binary-patch/vmw_diff gpp013_gpp014.hgr gpp015_gpp014.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp013_gpp014.hgr test.diff test.out > /dev/null
cmp gpp015_gpp014.hgr test.out

echo "+ gpp015_gpp016.hgr"
../../../../../utils/binary-patch/vmw_diff gpp015_gpp014.hgr gpp015_gpp016.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp015_gpp014.hgr test.diff test.out > /dev/null
cmp gpp015_gpp016.hgr test.out

echo "+ gpp017_gpp016.hgr"
../../../../../utils/binary-patch/vmw_diff gpp015_gpp016.hgr gpp017_gpp016.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp015_gpp016.hgr test.diff test.out > /dev/null
cmp gpp017_gpp016.hgr test.out

echo "+ gpp017_gpp018.hgr"
../../../../../utils/binary-patch/vmw_diff gpp017_gpp016.hgr gpp017_gpp018.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp017_gpp016.hgr test.diff test.out > /dev/null
cmp gpp017_gpp018.hgr test.out

echo "+ gpp019_gpp018.hgr"
../../../../../utils/binary-patch/vmw_diff gpp017_gpp018.hgr gpp019_gpp018.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp017_gpp018.hgr test.diff test.out > /dev/null
cmp gpp019_gpp018.hgr test.out

echo "+ gpp019_gpp020.hgr"
../../../../../utils/binary-patch/vmw_diff gpp019_gpp018.hgr gpp019_gpp020.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp019_gpp018.hgr test.diff test.out > /dev/null
cmp gpp019_gpp020.hgr test.out

echo "+ gpp021_gpp020.hgr"
../../../../../utils/binary-patch/vmw_diff gpp019_gpp020.hgr gpp021_gpp020.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp019_gpp020.hgr test.diff test.out > /dev/null
cmp gpp021_gpp020.hgr test.out

echo "+ gpp021_gpp022.hgr"
../../../../../utils/binary-patch/vmw_diff gpp021_gpp020.hgr gpp021_gpp022.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp021_gpp020.hgr test.diff test.out > /dev/null
cmp gpp021_gpp022.hgr test.out

echo "+ gpp023_gpp022.hgr"
../../../../../utils/binary-patch/vmw_diff gpp021_gpp022.hgr gpp023_gpp022.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp021_gpp022.hgr test.diff test.out > /dev/null
cmp gpp023_gpp022.hgr test.out

echo "+ gpp023_gpp024.hgr"
../../../../../utils/binary-patch/vmw_diff gpp023_gpp022.hgr gpp023_gpp024.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp023_gpp022.hgr test.diff test.out > /dev/null
cmp gpp023_gpp024.hgr test.out

echo "+ gpp001_gpp024.hgr"
../../../../../utils/binary-patch/vmw_diff gpp023_gpp024.hgr gpp001_gpp024.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp023_gpp024.hgr test.diff test.out > /dev/null
cmp gpp001_gpp024.hgr test.out

echo "+ gpp001_gpp002.hgr"
../../../../../utils/binary-patch/vmw_diff gpp001_gpp024.hgr gpp001_gpp002.hgr test.diff > /dev/null
../../../../../utils/binary-patch/vmw_patch gpp001_gpp024.hgr test.diff test.out > /dev/null
cmp gpp001_gpp002.hgr test.out





