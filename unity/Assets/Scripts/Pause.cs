using UnityEngine;

public class Pause : MonoBehaviour
{
    [SerializeField] private BuildChessboard chessboardBuilder;
    [SerializeField] private TurnManager turnManager;
    [SerializeField] private PieceDragger pieceDragger;

    private void Awake()
    {
        SetActive(false);
    }

    public void SetActive(bool isActive)
    {
        gameObject.SetActive(isActive);

        pieceDragger.enabled = !isActive;
    }

    public void OnContinue()
    {
        SetActive(false);
    }

    public void OnRestart()
    {
        chessboardBuilder.ReplacePieces();
        turnManager.ResetGame();
        SetActive(false);
    }

    public void OnExit()
    {
#if UNITY_EDITOR
        UnityEditor.EditorApplication.ExitPlaymode();
#else
        Application.Quit(0);
#endif
    }
}