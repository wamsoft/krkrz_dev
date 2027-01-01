import { createSignal, For } from "solid-js";
import { mount } from "@pocketjs/framework/solid";
import { Text, View } from "@pocketjs/framework/solid/components";
import { connectOverlay } from "@pocketjs/framework/overlay-host";

type State = { title: string };
type Command = { type: "press"; id: string; count: number };

function App() {
  const [count, setCount] = createSignal(0);
  const [title, setTitle] = createSignal("吉里吉里からの通知を待っています");
  const overlay = connectOverlay<State, Command>((s) => setTitle(s.title));
  const items = ["はじめから", "つづきから", "設定", "終了"];
  return (
    <View class="w-full h-full flex-row gap-4 p-4 bg-slate-900">
      <View class="w-[220] flex-col gap-2">
        <Text class="text-2xl text-white font-bold">タイトル画面</Text>
        <Text class="text-sm text-slate-300">{title()}</Text>
        <For each={items}>
          {(label) => (
            <View
              class="px-4 py-2 rounded-xl bg-blue-600 focus:bg-orange-500 transition duration-150"
              focusable
              onPress={() => { setCount(count() + 1); overlay.send({ type: "press", id: label, count: count() }); }}
            >
              <Text class="text-base text-white font-bold">{label}</Text>
            </View>
          )}
        </For>
        <Text class="text-sm text-emerald-400">押した回数: {count()}</Text>
      </View>
      <View class="w-[376] flex-col gap-2 p-3 rounded-xl bg-slate-800">
        <Text class="text-lg text-amber-300 font-bold">折り返しと禁則の確認</Text>
        <Text class="text-base text-white text-wrap">
          吾輩は猫である。名前はまだ無い。どこで生れたかとんと見当がつかぬ。何でも薄暗いじめじめした所でニャーニャー泣いていた事だけは記憶している。「かぎ括弧」や、句読点。が行頭に来ないことを確かめる。
        </Text>
        <Text class="text-sm text-slate-300 text-wrap">English words wrap at spaces, 漢字かな交じりは文字単位で折り返す。</Text>
        <Text class="text-xs text-slate-400">記号: ①②③ ♪ ☆ 〜 — 𠮷野家 (サロゲート)</Text>
      </View>
    </View>
  );
}

mount(() => <App />);
