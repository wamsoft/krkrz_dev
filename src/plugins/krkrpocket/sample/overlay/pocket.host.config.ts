import { defineHostConfig } from "@pocketjs/framework/host-config";

export default defineHostConfig({
  host: "../../host/pocket.host.json",
  app: {
    id: "krkrz.pocket.overlay",
    title: "krkrpocket overlay",
    version: "0.1.0",
    entry: "main.tsx",
    output: "overlay",
    framework: "solid",
    viewport: { fixed: { logical: [640, 360], presentation: "native" } },
    features: ["text.glyphs.baked", "input.buttons", "input.cursor"],
  },
});
