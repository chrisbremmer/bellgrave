# Verification

Verified matching GBDK builds and controller replays in PyBoy and the Cabinet core.

Expected SHA-256 is `cf4d3ae5be498855d3aabf99350294a3f657aef26ab53195dbb8f039fa285a29`.

The progress, setback and retry routes start from power-on with PyBoy 2.7.0. Each pair in tests/traces.json contains held buttons and a frame count. An empty button string represents idle input. The check compares rendered RGB pixels against the captured frames listed in tests/keyframes.json. A changed ROM needs fresh evidence. Physical cartridge boot, controls and sound have not been tested.

The cover is original promotional artwork. Screenshots show frames rendered by the recorded controller replays.
