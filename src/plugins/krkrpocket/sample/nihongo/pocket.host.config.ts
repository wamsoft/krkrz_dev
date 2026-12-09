import { defineHostConfig } from "@pocketjs/framework/host-config";

// 文字の計測・折り返し・描画を吉里吉里Z のフォント機構に任せる (text.layout.native)。
// 焼き込みアトラスは作られないので、使う文字を事前に列挙しなくてよい
export default defineHostConfig({
  host: "../../host/pocket.host.json",
  app: {
    id: "krkrz.pocket.nihongo",
    title: "krkrpocket nihongo",
    version: "0.1.0",
    entry: "main.tsx",
    output: "nihongo",
    framework: "solid",
    viewport: { fixed: { logical: [640, 360], presentation: "native" } },
    features: ["text.layout.native", "input.buttons", "input.cursor"],
  },
});
