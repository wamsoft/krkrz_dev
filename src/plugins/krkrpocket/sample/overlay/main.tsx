import { createSignal, For } from "solid-js";
import { mount } from "@pocketjs/framework/solid";
import { Text, View } from "@pocketjs/framework/solid/components";
import { connectOverlay } from "@pocketjs/framework/overlay-host";

// 透過の確認用: いちばん外側は背景を塗らず、半透明のパネルと不透明のボタンだけを置く
type State = { title: string };
type Command = { type: "press"; id: string; count: number };

function App() {
  const [count, setCount] = createSignal(0);
  const [title, setTitle] = createSignal("waiting for TJS");
  const overlay = connectOverlay<State, Command>((s) => setTitle(s.title));
  const items = ["Save", "Load", "Back"];
  return (
    <View class="w-full h-full flex-row items-end justify-end p-4">
      <View class="w-[260] flex-col gap-2 p-3 rounded-xl bg-slate-900 opacity-70">
        <Text class="text-lg text-white font-bold">オーバーレイ</Text>
        <Text class="text-sm text-slate-300">{title()}</Text>
        <For each={items}>
          {(label) => (
            <View
              class="px-4 py-2 rounded-xl bg-blue-600 focus:bg-orange-500"
              focusable
              onPress={() => { setCount(count() + 1); overlay.send({ type: "press", id: label, count: count() }); }}
            >
              <Text class="text-base text-white font-bold">{label}</Text>
            </View>
          )}
        </For>
      </View>
    </View>
  );
}

mount(() => <App />);
