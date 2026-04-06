#!/bin/bash

project="FiresThousandSuns"

rm -rf Binaries Intermediate .vs Saved
mv "$project.sln" "$project.sln.old"
cd Plugins/Coosys/
rm -rf Binaries Intermediate
cd -
