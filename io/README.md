# io

`#include "nsbsw/io/<Header>.h"`, `namespace nsbsw::io`. Depends on ROOT only.

- `Chain.h`: `ReadInputFiles` (one `.root` or a `.txt` list, `#` comments), `OpenChain(tree, input | files)` (throws if the tree is missing)
- `Leaves.h`: `HasLeaf`, `RequireLeaf(tree, name, "Float_t")` (throws when missing or the wrong type; TTreeReader only notices at the first entry)
- `ProgressBar.h`: `ProgressBar pb("events", n); pb.Update(); pb.Finish();`. Cheap per event (redraws once per percent or second); plain line per 10% when output isn't a terminal (condor logs)
